#include "mqtt.h"
#include <Arduino.h>

MQTT::MQTT(const char *server,
           int port,
           const char *username,
           const char *password)
    : _server(server),
      _port(port),
      _username(username),
      _password(password),
      _client(_wifiClient)
{
}

void MQTT::begin()
{
    _wifiClient.setInsecure();
    _client.setServer(_server, _port);
}

void MQTT::loop()
{
    if (!_client.connected())
    {
        reconnect();
    }
    _client.loop();
}

bool MQTT::publish(const char *topic, const char *payload)
{
    if (!_client.connected())
        return false;

    return _client.publish(topic, payload);
}

bool MQTT::isConnected()
{
    return _client.connected();
}

void MQTT::reconnect()
{
    while (!_client.connected())
    {
        Serial.print("MQTT connecting... ");

        String clientId = "esp32_" + WiFi.macAddress();

        if (_client.connect(clientId.c_str(),
                            _username,
                            _password))
        {
            Serial.println("connected");
        }
        else
        {
            Serial.print("failed, rc=");
            Serial.println(_client.state());
            delay(2000);
        }
    }
}
