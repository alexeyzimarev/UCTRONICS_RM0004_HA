# UCTRONICS LCD Display

Drives the small 160×80 colour LCD on UCTRONICS Raspberry Pi racks, such as
the Pi 5 rack (SKU RM0004), from Home Assistant OS.

![The CPU page](https://raw.githubusercontent.com/alexeyzimarev/UCTRONICS_RM0004_HA/main/uc_tronics_display/logo.png)

The screen cycles through four pages, two seconds each:

- the host's LAN IP address and CPU use
- RAM use
- CPU temperature
- disk use of the Home Assistant data partition

## Enable I2C first

Home Assistant OS turns I2C off, and the app can't reach the screen without
it. The easiest way to turn it on is the
[HassOS I2C Configurator](https://community.home-assistant.io/t/add-on-hassos-i2c-configurator/264167)
app (repository `https://github.com/adamoutler/HassOSConfigurator`):

1. Install it and turn **Protection mode** off on its **Info** tab. Otherwise
   it can't change the boot partition, even though its log still ends with
   "This Configurator did it's job".
2. Start it, and check that its log shows `adding dtparam=i2c_arm=on to …`.
3. Shut down the host, unplug the power for a few seconds and plug it back in.
   Do this twice.
4. Start the configurator again. When it says `Found i2c access!`, uninstall
   it.

After you install this app, its Documentation tab has the full steps and
troubleshooting.

This is a fixed fork of UCTRONICS's own app, which no longer installs on
current Home Assistant OS.
