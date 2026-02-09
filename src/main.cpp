#include <Arduino.h>
#include "wifiHandler.h"
#include "dhtHandler.h"
#include "mqtt.h"
#include "timestamp.h"

#define LED_PIN 2
WifiHandler wifi;
DhtHandler dhtMain;

MQTT mqtt(
    "2e70429d12ea443a9d79de33fea40278.s1.eu.hivemq.cloud",
    8883,
    "haimTest",
    "Test1234!");

void setup()
{
  Serial.begin(9600);
  dhtMain.begin();
  delay(2000);
  wifi.connectToWiFi();
  mqtt.begin();
  initTime();
  Serial.println("Setup Complete");
}

void loop()
{
  static unsigned long lastSend = 0;
  getTimestamp().c_str();
  mqtt.loop();

  if (millis() - lastSend > 60000)
  {
    lastSend = millis();

    dhtMain.readDHT();

    float t = dhtMain.getTemperature();
    float h = dhtMain.getHumidity();

    if (isnan(t) || isnan(h))
    {
      return;
    }

    char payload[128];
    snprintf(payload, sizeof(payload),
             "{\"temperature\": %.1f, \"humidity\": %.1f, \"timestamp\": \"%s\"}",
             t, h, getTimestamp().c_str());

    mqtt.publish("api/homeSensor", payload);

    Serial.println(payload);
  }
}
