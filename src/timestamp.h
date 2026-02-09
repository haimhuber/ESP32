#ifndef TIMESTAMP_H
#define TIMESTAMP_H

#include <Arduino.h>
#include <time.h>

// === NTP settings ===
static const char *NTP_SERVER = "pool.ntp.org";
static const long GMT_OFFSET_SEC = 2 * 3600; // Israel UTC+2
static const int DAYLIGHT_OFFSET_SEC = 3600; // Daylight saving

// Call once after WiFi is connected
inline void initTime()
{
    configTime(GMT_OFFSET_SEC,
               DAYLIGHT_OFFSET_SEC,
               NTP_SERVER);

    struct tm timeinfo;
    while (!getLocalTime(&timeinfo))
    {
        delay(500);
    }
}

// ISO 8601 timestamp: YYYY-MM-DDTHH:MM:SS
inline String getTimestamp()
{
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo))
    {
        return "1970-01-01T00:00:00";
    }

    char buffer[25];
    strftime(buffer,
             sizeof(buffer),
             "%Y-%m-%dT%H:%M:%S",
             &timeinfo);

    return String(buffer);
}

#endif
