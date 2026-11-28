# UCTRONICS LCD Display

This app drives the 160×80 colour LCD on UCTRONICS Raspberry Pi racks, such as
the Pi 5 rack (SKU RM0004). The screen sits on the Pi's I2C bus at address
`0x18`.

It is not for the racks with a monochrome OLED (SSD1306). For those, use an
SSD1306 app such as [HAOS OLED Info Display](https://github.com/oipy-poipy/HAOS-OLED-Display).

## What the screen shows

The screen cycles through four pages, two seconds each:

| Page | Shows |
| --- | --- |
| CPU | The host's LAN IP address, and CPU use over the last cycle |
| RAM | Memory in use, not counting disk cache |
| Temperature | CPU temperature in °C |
| Disk | Use of the Home Assistant data partition (SD card, USB or NVMe) |

The bar under each value fills in steps of 10%.

The IP address is the host's wired address if it has one, otherwise its
Wi-Fi address.

## Before you install: enable I2C

Home Assistant OS turns I2C off, and you can't use `raspi-config` to turn it
on. Use one of these two methods.

### With the HassOS I2C Configurator app

1. Install the [HassOS I2C Configurator](https://community.home-assistant.io/t/add-on-hassos-i2c-configurator/264167).
2. On its **Info** tab, turn **Protection mode** off. With protection mode
   on, the configurator can't change the boot partition. Its log then says
   "Detected Protection Mode is enabled", but it still ends with "This
   Configurator did it's job", so check the log.
3. Start it. The log must show lines like
   `adding dtparam=i2c_arm=on to mmcblk0p1 config.txt`.
4. Shut down the host (**Settings** → **System** → **⋮** → **Restart** →
   **Shut down system**), unplug the power for a few seconds and plug it back
   in. Do this twice: the first boot picks up the new files and the second
   one turns I2C on.
5. Start the configurator again. It should say `Found i2c access!`.
6. Uninstall the configurator. It doesn't need to run again.

### With an SD card reader

Follow [Enable I2C](https://www.home-assistant.io/common-tasks/os/#enable-i2c)
in the Home Assistant documentation.

## Install and start

1. Install this app and start it. **Start on boot** is on by default.
2. Check the **Log** tab. It should show `Starting the UCTRONICS LCD display`
   and then `LCD initialised`.

If you also have UCTRONICS's original **UCTronics Display** app installed,
uninstall it so the two apps don't drive the screen at the same time.

## Troubleshooting

**The screen only shows the UCTRONICS logo.** That's the panel's start-up
screen. It stays until an app draws on the display. Check that this app is
running. If it is and the log shows `LCD initialised`, check that the screen's
cable is seated: writes to a disconnected screen fail without an error.

**The log says `/dev/i2c-1 not found`.** I2C isn't enabled yet. See
[Before you install: enable I2C](#before-you-install-enable-i2c).

**The log says `Could not open the LCD on /dev/i2c-1`.** The I2C bus exists
but the app can't open it. Restart the app, and if that doesn't help, reboot
the host.

**The IP address shows `xxx.xxx.xxx.xxx`.** The host has no IPv4 address on
any network interface.

## Permissions

The app only gets the I2C bus (`/dev/i2c-1`) and the host network, which it
needs to read the LAN IP address. It doesn't use the Home Assistant API or
full hardware access, so protection mode can stay on.
