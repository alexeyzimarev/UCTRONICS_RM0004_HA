#include "rpiInfo.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/statvfs.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>

/*
* Interfaces that belong to Docker or the Supervisor rather than the LAN.
*/
static int is_container_interface(const char *name)
{
  return strncmp(name, "docker", 6) == 0
      || strncmp(name, "hassio", 6) == 0
      || strncmp(name, "veth", 4) == 0
      || strncmp(name, "br-", 3) == 0;
}

/*
* Get the LAN IPv4 address.
*
* Upstream read eth0 only. Home Assistant OS names the Pi's Ethernet port
* end0, so look at every interface instead: skip loopback and container
* interfaces, and prefer a wired address over a Wi-Fi (wl*) one.
* Needs host_network: true, or the app only sees its own container network.
*/
char* get_ip_address(void)
{
  static char address[INET_ADDRSTRLEN];
  struct ifaddrs *interfaces;
  struct ifaddrs *ifa;
  int best_rank = 0;

  strcpy(address, "xxx.xxx.xxx.xxx");
  if (getifaddrs(&interfaces) != 0)
  {
    return address;
  }

  for (ifa = interfaces; ifa != NULL; ifa = ifa->ifa_next)
  {
    if (ifa->ifa_addr == NULL || ifa->ifa_addr->sa_family != AF_INET)
      continue;
    if ((ifa->ifa_flags & IFF_LOOPBACK) || !(ifa->ifa_flags & IFF_UP))
      continue;
    if (is_container_interface(ifa->ifa_name))
      continue;

    int rank = strncmp(ifa->ifa_name, "wl", 2) == 0 ? 1 : 2;
    if (rank > best_rank)
    {
      inet_ntop(AF_INET, &((struct sockaddr_in *)ifa->ifa_addr)->sin_addr,
                address, sizeof(address));
      best_rank = rank;
    }
  }

  freeifaddrs(interfaces);
  return address;
}

/*
* Get RAM size and the RAM still available, in GB.
*
* Upstream used MemFree, which counts the kernel's disk cache as used and
* makes RAM look almost full. MemAvailable is what free(1) reports.
*/
void get_cpu_memory(float *Totalram, float *freeram)
{
  char line[128];
  char key[64];
  unsigned long value = 0;
  FILE *fp = fopen("/proc/meminfo", "r");

  if (fp == NULL)
  {
    return;
  }
  while (fgets(line, sizeof(line), fp))
  {
    if (sscanf(line, "%63s %lu", key, &value) != 2)
      continue;
    if (strcmp(key, "MemTotal:") == 0)
      *Totalram = value / 1000.0 / 1000.0;
    else if (strcmp(key, "MemAvailable:") == 0)
      *freeram = value / 1000.0 / 1000.0;
  }
  fclose(fp);
}

/*
* Get the size and used space of the data partition, in MiB.
*
* The app's root filesystem lives on the Home Assistant OS data partition, so
* "/" reports that partition wherever it is: SD card, USB or NVMe.
* Upstream returned whole GiB, which skews the percentage on small cards.
*/
void get_sd_memory(uint32_t *MemSize, uint32_t *freesize)
{
  struct statvfs disk;

  *MemSize = 0;
  *freesize = 0;
  if (statvfs("/", &disk) != 0)
  {
    return;
  }
  unsigned long long total = (unsigned long long)disk.f_frsize * disk.f_blocks;
  unsigned long long free = (unsigned long long)disk.f_frsize * disk.f_bfree;
  *MemSize = total >> 20;
  *freesize = (total - free) >> 20;   /* the caller treats this as used space */
}

/*
* Extra disk, added to the data partition's figures.
*
* Upstream ran `df -l | grep /dev/sda` here for Raspberry Pi OS with a USB
* drive, and closed the popen() stream with fclose(), leaving a zombie process
* behind on every disk page. Under Home Assistant OS, get_sd_memory() already
* covers the data partition, so there is nothing to add.
*/
uint8_t get_hard_disk_memory(uint16_t *diskMemSize, uint16_t *useMemSize)
{
  *diskMemSize = 0;
  *useMemSize = 0;
  return 0;
}

/*
* Get the SoC temperature.
*/
uint8_t get_temperature(void)
{
  FILE *fd;
  unsigned int temp = 0;

  fd = fopen("/sys/class/thermal/thermal_zone0/temp", "r");
  if (fd == NULL)
  {
    return 0;
  }
  if (fscanf(fd, "%u", &temp) != 1)
  {
    temp = 0;
  }
  fclose(fd);
  double celsius = temp / 1000.0;
  return (uint8_t)(TEMPERATURE_TYPE == FAHRENHEIT ? celsius * 1.8 + 32 : celsius);
}

/*
* Get CPU usage in percent since the previous call.
*
* Upstream parsed `top`, whose output differs between BusyBox (Home Assistant
* OS) and procps, so it showed 100% or more. /proc/stat is the same everywhere.
* The first call returns the average since boot.
*/
uint8_t get_cpu_message(void)
{
  static unsigned long long prev_total = 0;
  static unsigned long long prev_idle = 0;
  unsigned long long user = 0, nice = 0, system = 0, idle = 0;
  unsigned long long iowait = 0, irq = 0, softirq = 0, steal = 0;
  FILE *fp = fopen("/proc/stat", "r");

  if (fp == NULL)
  {
    return 0;
  }
  int fields = fscanf(fp, "cpu %llu %llu %llu %llu %llu %llu %llu %llu",
                      &user, &nice, &system, &idle,
                      &iowait, &irq, &softirq, &steal);
  fclose(fp);
  if (fields < 4)
  {
    return 0;
  }

  unsigned long long idle_all = idle + iowait;
  unsigned long long total = user + nice + system + idle_all + irq + softirq + steal;
  unsigned long long d_total = total - prev_total;
  unsigned long long d_idle = idle_all - prev_idle;
  prev_total = total;
  prev_idle = idle_all;

  if (d_total == 0)
  {
    return 0;
  }
  return (uint8_t)((d_total - d_idle) * 100 / d_total);
}
