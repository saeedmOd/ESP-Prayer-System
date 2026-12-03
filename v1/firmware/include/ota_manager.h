#ifndef OTA_MANAGER_H
#define OTA_MANAGER_H

#include <Arduino.h>

class OTAManager
{
public:

    void begin();
    void handle();

    // HTTP OTA - update from URL. expectedMd5 (32 hex chars) is mandatory;
    // the image is rejected if the downloaded data does not match.
    bool updateFromURL(const String &url, const String &expectedMd5);

    // Status
    bool isUpdating();

    String getLastError();

private:

    bool initialized = false;

    bool updating = false;

    String lastError = "";
};


extern OTAManager OTA;

#endif
