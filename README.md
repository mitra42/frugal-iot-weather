# Frugal IoT Weather

A low-cost, open-source, solid-state weather station built on [Frugal-IoT](https://github.com/mitra42/frugal-iot).

Everything about it - concept, sensors, power, connectivity, enclosure - is in the
[wiki](https://github.com/mitra42/frugal-iot-weather/wiki).

## Building

PlatformIO: `pio run -e fiot02 -t upload` (or `fiot03`, `s2_mini`).

Arduino IDE: install the **Frugal-IoT** library (and **LoRaMesher** for fiot03); board and
menu settings are at the top of `frugal-iot-weather.ino`.

For the node to join the dashboard by itself, create `platformio-secrets-local.ini` beside
`platformio.ini` (never committed) containing the enrolment secret from the dashboard's
gear icon > Nodes > Enrolment secret:
```
[common]
build_flags_secrets = '-D SYSTEM_MQTT_ENROL_SECRET="paste-it-here"'
```
In the Arduino IDE, put `#define SYSTEM_MQTT_ENROL_SECRET "paste-it-here"` in
`platform-secrets-local.h` instead.

Without it the node waits on the Nodes card of the Dashboard for an administrator to approve it.
