# UCTRONICS rack display for Home Assistant

A Home Assistant app repository for the small colour LCD on UCTRONICS
Raspberry Pi racks, such as the Pi 5 rack (SKU RM0004).

[![Open your Home Assistant instance and show the add app repository dialog with this repository's URL pre-filled.](https://my.home-assistant.io/badges/supervisor_add_addon_repository.svg)](https://my.home-assistant.io/redirect/supervisor_add_addon_repository/?repository_url=https%3A%2F%2Fgithub.com%2Falexeyzimarev%2FUCTRONICS_RM0004_HA)

## Apps

### [UCTRONICS LCD Display](uc_tronics_display)

![The CPU page](uc_tronics_display/logo.png)

The screen cycles through the host's IP address and CPU, RAM, temperature and
disk use. You need I2C enabled on the host first; the
[app documentation](uc_tronics_display/DOCS.md) explains how.

## Install

1. Click the button above, or add
   `https://github.com/alexeyzimarev/UCTRONICS_RM0004_HA` under **Settings** →
   **Apps** → **Install app** → **⋮** → **Repositories**.
2. Install **UCTRONICS LCD Display** and start it.

## About this fork

This is a fork of
[UCTRONICS/UCTRONICS_RM0004_HA](https://github.com/UCTRONICS/UCTRONICS_RM0004_HA),
which no longer installs on current Home Assistant OS. The
[changelog](uc_tronics_display/CHANGELOG.md) lists what's fixed.
