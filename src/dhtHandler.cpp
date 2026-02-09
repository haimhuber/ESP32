#include "dhtHandler.h"
#include <DHT.h>
#include <Arduino.h>

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

void DhtHandler::begin()
{
    dht.begin();
}

void DhtHandler::readDHT()
{
    humidity = dht.readHumidity();
    temperature = dht.readTemperature();

    if (isnan(humidity) || isnan(temperature))
    {
        Serial.println("❌ DHT read failed");
        return;
    }
}

float DhtHandler::getTemperature()
{
    return temperature;
}

float DhtHandler::getHumidity()
{
    return humidity;
}
