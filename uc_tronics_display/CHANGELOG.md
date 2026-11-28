# Changelog

## 1.2.0

The first release of this fork, based on version 1.1.2 of
[UCTRONICS's app](https://github.com/UCTRONICS/UCTRONICS_RM0004_HA).

### Fixed

- The app installs on current Home Assistant OS again. It failed with
  `base name ($BUILD_FROM) should not be blank`.
- The IP address is the host's LAN address, not `172.30.32.1`.
- CPU use is correct. It showed 100% or more.
- RAM use no longer counts disk cache as used.
- Disk use is measured in MiB, not whole GiB, so it's accurate on small cards.
- The disk page no longer leaves a zombie process behind on every cycle.

### Changed

- The app is a prebuilt image, so installing it no longer compiles code on the
  Pi.
- The app only gets the I2C bus and the host network. It no longer asks for
  full hardware access, `SYS_ADMIN` or the Supervisor API.
- The app is built for 64-bit Home Assistant OS (`aarch64`) only. The 32-bit
  architectures are deprecated.
