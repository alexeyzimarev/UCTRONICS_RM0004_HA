# UCTRONICS LCD Display

Drives the small 160×80 colour LCD on UCTRONICS Raspberry Pi racks, such as
the Pi 5 rack (SKU RM0004), from Home Assistant OS.

![The CPU page](https://raw.githubusercontent.com/alexeyzimarev/UCTRONICS_RM0004_HA/main/uc_tronics_display/logo.png)

The screen cycles through four pages, two seconds each:

- the host's LAN IP address and CPU use
- RAM use
- CPU temperature
- disk use of the Home Assistant data partition

You need I2C enabled on the host first. The Documentation tab explains how.

This is a fixed fork of UCTRONICS's own app, which no longer installs on
current Home Assistant OS.
