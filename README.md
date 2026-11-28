# UCTRONICS rack display for Home Assistant

A Home Assistant app repository for the small colour LCD on UCTRONICS
Raspberry Pi racks, such as the Pi 5 rack (SKU RM0004).

[![Open your Home Assistant instance and show the add app repository dialog with this repository's URL pre-filled.](https://my.home-assistant.io/badges/supervisor_add_addon_repository.svg)](https://my.home-assistant.io/redirect/supervisor_add_addon_repository/?repository_url=https%3A%2F%2Fgithub.com%2Falexeyzimarev%2FUCTRONICS_RM0004_HA)

## Apps

### [UCTRONICS LCD Display](uc_tronics_display)

![The CPU page](uc_tronics_display/logo.png)

The screen cycles through the host's IP address and CPU, RAM, temperature and
disk use.

## Install

### 1. Enable I2C

The screen is on the Pi's I2C bus, and Home Assistant OS turns I2C off. You
can't use `raspi-config` to turn it on, so use the
[HassOS I2C Configurator](https://community.home-assistant.io/t/add-on-hassos-i2c-configurator/264167)
app by Adam Outler:

1. [Add the HassOS Configurator repository](https://my.home-assistant.io/redirect/supervisor_add_addon_repository/?repository_url=https%3A%2F%2Fgithub.com%2Fadamoutler%2FHassOSConfigurator)
   (`https://github.com/adamoutler/HassOSConfigurator`) and install
   **HassOS I2C Configurator**.
2. On its **Info** tab, turn **Protection mode** off. With protection mode on,
   the configurator can't change the boot partition. Its log says "Detected
   Protection Mode is enabled", but it still ends with "This Configurator did
   it's job", so read the whole log.
3. Start it. The log must show lines like
   `adding dtparam=i2c_arm=on to mmcblk0p1 config.txt`. The partition is
   `sda1` or `nvme0n1p1` if you boot from USB or NVMe.
4. Shut down the host (**Settings** → **System** → **⋮** → **Restart** →
   **Shut down system**), unplug the power for a few seconds and plug it back
   in. Do this twice: the first boot picks up the new files and the second one
   turns I2C on. Restarting only Home Assistant isn't enough.
5. Start the configurator again. It should say `Found i2c access!`.
6. Uninstall the configurator, so it doesn't stay installed with protection
   mode off.

If you'd rather not run an app with protection mode off, follow
[Enable I2C](https://www.home-assistant.io/common-tasks/os/#enable-i2c) in
the Home Assistant documentation, which edits the SD card from another
computer.

### 2. Install the display app

1. Click the button at the top, or add
   `https://github.com/alexeyzimarev/UCTRONICS_RM0004_HA` under **Settings** →
   **Apps** → **Install app** → **⋮** → **Repositories**.
2. Install **UCTRONICS LCD Display** and start it. Its log should show
   `Starting the UCTRONICS LCD display`, and the screen starts cycling within
   a few seconds.

If something doesn't work, see Troubleshooting in the
[app documentation](uc_tronics_display/DOCS.md#troubleshooting).

## About this fork

This is a fork of
[UCTRONICS/UCTRONICS_RM0004_HA](https://github.com/UCTRONICS/UCTRONICS_RM0004_HA),
which no longer installs on current Home Assistant OS. The
[changelog](uc_tronics_display/CHANGELOG.md) lists what's fixed.
