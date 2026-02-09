#ifndef DHT_HANDLER_H
#define DHT_HANDLER_H

class DhtHandler
{
public:
    void begin();
    void readDHT();

    float getTemperature();
    float getHumidity();

private:
    float temperature = 0.0;
    float humidity = 0.0;
};

#endif
