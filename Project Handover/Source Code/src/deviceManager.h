#ifndef DEVICEMANAGER_H
#define DEVICEMANAGER_H

#include <Arduino.h>
#include <map>
#include "device.h"
#include "deviceFactory.h"

// Owns the Device instances created from the server configuration.
class DeviceManager {
public:
    void addDevice(const std::array<int, 4>& gpios, const String& profileName, const String& device_name);
    void removeDevice(const String& device_name);
    void updateDevices(const String& devicesJson);
    std::map<String, Device*>& getDevices();
    void printDevices();

private:
    std::map<String, Device*> _devices;
};

#endif
