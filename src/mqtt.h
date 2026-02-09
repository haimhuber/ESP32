#ifndef MQTT_H
#define MQTT_H

#include <PubSubClient.h>
#include <WiFiClientSecure.h>

class MQTT
{
public:
    MQTT(const char *server,
         int port,
         const char *username,
         const char *password);

    void begin();
    void loop();

    bool publish(const char *topic, const char *payload);
    bool isConnected();

private:
    const char *_server;
    int _port;
    const char *_username;
    const char *_password;

    WiFiClientSecure _wifiClient; // ✅ TLS
    PubSubClient _client;

    void reconnect();
};

#endif
