#!/usr/bin/with-contenv bashio

if [ ! -e /dev/i2c-1 ]; then
    bashio::log.fatal "/dev/i2c-1 not found. Enable I2C on the host first (HassOS I2C Configurator, then two full reboots)."
    exit 1
fi

bashio::log.info "Starting the UCTRONICS LCD display"
exec /lcd_display/display
