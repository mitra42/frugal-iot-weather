/* frugal-iot-weather - a low-cost, solid-state weather station on Frugal-IoT
 *
 * See https://github.com/mitra42/frugal-iot-weather/wiki
 *
 * Sensors supported:
 * Currently all on the board's I2C:
 *   AHT20 + BMP280 breakout - temperature and humidity (AHT20), pressure (BMP280)
 *   BH1750                  - light, in lux
 *
 * Boards: fiot02 (Frugal-IoT sensor board), fiot03 (Frugal-IoT LoRa board), Lolin S2 Mini.
 * Board pins (I2C, sensor rail, battery) come from the library's _settings.h.
 *
 * PlatformIO: see platformio.ini.
 * Arduino IDE: Tools > Board is "ESP32C3 Dev Module" (fiot02), "ESP32S3 Dev Module" (fiot03) or
 * "LOLIN S2 Mini". On fiot02/fiot03 set Tools > USB CDC On Boot > Enabled. Set Tools > Partition
 * Scheme > "No OTA (2MB APP/2MB SPIFFS)" - over-the-air updates still work, partitions.csv sets the
 * real layout and the menu only raises the size limit the IDE checks against. For fiot03 also
 * install the LoRaMesher library. Keep every file in this folder together: platform.h holds the
 * settings the library itself needs (generated from platformio.ini), and partitions.csv makes the
 * build fit in flash.
 */

// ===== Configuration ===========================================================================
// Before the include, so the library's own defaults give way to these.

// Use the captive portal to set:
// * WiFi SSID and passworkd

// The cycle
#define SYSTEM_POWER_CYCLE_MS      15000   // 15 s between readings - for testing
//#define SYSTEM_POWER_CYCLE_MS    300000  // 5 min - for the field
#define SYSTEM_POWER_WAKE_MS       10000   // Awake this long each cycle, for the dashboard

// The BMP280's address. The library does not scan for it: it tries only this one, 0x76 by default,
// and reports "wrong chip id" if nothing is there. The AHT20+BMP280 breakout has it at 0x77.
#define SENSOR_BMP280_ADDRESS      0x77

// The Frugal-IoT dashboard. Org, project and server can be overridden in platformio-secrets-local.ini.
// The node enrols itself with the secret - from the dashboard's gear icon -> Nodes -> Enrolment
// secret - and then has its own credential. With no secret it is refused and listed on that Nodes
// card for an administrator to approve, which also works.
#ifndef SYSTEM_FRUGAL_ORG
  #define SYSTEM_FRUGAL_ORG        "dev"
#endif
#ifndef SYSTEM_FRUGAL_PROJECT
  #define SYSTEM_FRUGAL_PROJECT    "developers"
#endif
#ifndef SYSTEM_MQTT_HOST
  #define SYSTEM_MQTT_HOST         "frugaliot.naturalinnovation.org"
#endif
#ifndef SYSTEM_MQTT_ENROL_SECRET   // In platformio-secrets-local.ini (or platform-secrets-local.h for Arduino IDE), never here
  #define SYSTEM_MQTT_ENROL_SECRET ""
#endif
// ===============================================================================================

#include "Frugal-IoT.h"

System_Frugal frugal_iot(SYSTEM_FRUGAL_ORG, SYSTEM_FRUGAL_PROJECT, "Weather", "Frugal IoT Weather Station");

void setup() {
  // Battery sensor has to come before pre_setup, all others should come after
  #ifdef SENSOR_BATTERY_PIN
    frugal_iot.configure_battery(SENSOR_BATTERY_PIN, SENSOR_BATTERY_VOLTAGE_DIVIDER);
  #endif
  // Awake for SYSTEM_POWER_WAKE_MS of every SYSTEM_POWER_CYCLE_MS, asleep for the rest.
  #ifdef SYSTEM_LORAMESHER_WANT // fiot03: sensors and WiFi off between readings, LoRaMesher light-sleeps the CPU
    frugal_iot.configure_power(Power_Lora, SYSTEM_POWER_CYCLE_MS, SYSTEM_POWER_WAKE_MS);
  #else                         // Deep sleep - each wake is a restart
    frugal_iot.configure_power(Power_Deep, SYSTEM_POWER_CYCLE_MS, SYSTEM_POWER_WAKE_MS);
  #endif
  // For testing - awake all the time, so the captive portal and dashboard always respond.
  // Comment out the #ifdef block above and uncomment this:
  //frugal_iot.configure_power(Power_Loop, SYSTEM_POWER_CYCLE_MS, SYSTEM_POWER_CYCLE_MS);

  frugal_iot.pre_setup(); // Serial, file system, main config

  frugal_iot.configure_mqtt_enrolled(SYSTEM_MQTT_HOST, SYSTEM_MQTT_ENROL_SECRET);

  // Use the AHT20's temperature. The BMP280 also publishes bmp280/temperature, which is only for
  // compensating its own pressure reading and is inaccurate as ambient - ignore it.
  frugal_iot.sensors->add(new Sensor_AHT20("AHT20"));                         // aht20/temperature, humidity
  frugal_iot.sensors->add(new Sensor_BMP280("BMP280", SENSOR_BMP280_ADDRESS)); // bmp280/pressure
  frugal_iot.sensors->add(new Sensor_BH1750("lux", "Light", SENSOR_BH1750_ADDRESS, &I2C_WIRE, true));

  frugal_iot.setup(); // After all the sensors, actuators and controls are added
  Serial.println(F("Frugal IoT Weather Starting Loop"));
}

void loop() {
  frugal_iot.loop();
}
