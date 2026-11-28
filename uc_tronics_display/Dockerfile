# https://contributors.home-assistant.io/apps/guides/dockerfile/
# Give BUILD_FROM a default: current Supervisors no longer pass one without the
# deprecated build.yaml, and an empty one fails with
# "base name ($BUILD_FROM) should not be blank".
ARG BUILD_FROM=ghcr.io/home-assistant/base:3.24
FROM ${BUILD_FROM}

# Compile once at build time instead of on every start, then drop the compiler.
COPY lcd_display/ /lcd_display/
RUN apk add --no-cache --virtual .build-deps build-base linux-headers \
    && make -C /lcd_display \
    && apk del .build-deps

COPY run.sh /
RUN chmod a+x /run.sh

CMD [ "/run.sh" ]
