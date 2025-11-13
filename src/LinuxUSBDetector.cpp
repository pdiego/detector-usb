#include "LinuxUSBDetector.h"

// Only compile this file on Linux
#ifndef _WIN32

#include <fstream>
#include <sstream>
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

// LinuxUSBDevice implementation
LinuxUSBDetector::LinuxUSBDevice::LinuxUSBDevice(
    const std::string& id, 
    const std::string& desc, 
    bool usb3, 
    int speed)
    : m_id(id)
    , m_description(desc)
    , m_isUSB3(usb3)
    , m_speedMbps(speed)
{
}

std::string LinuxUSBDetector::LinuxUSBDevice::getId() const {
    return m_id;
}

std::string LinuxUSBDetector::LinuxUSBDevice::getDescription() const {
    return m_description;
}

bool LinuxUSBDetector::LinuxUSBDevice::isUSB3() const {
    return m_isUSB3;
}

int LinuxUSBDetector::LinuxUSBDevice::getSpeedMbps() const {
    return m_speedMbps;
}

// LinuxUSBDetector implementation
std::string LinuxUSBDetector::getPlatformName() const {
    return "Linux";
}

std::string LinuxUSBDetector::readSysfsFile(const std::string& path) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        return "";
    }

    std::string content;
    std::getline(file, content);
    
    // Trim whitespace
    content.erase(content.find_last_not_of(" \n\r\t") + 1);
    
    return content;
}

std::vector<std::shared_ptr<IUSBDevice>> LinuxUSBDetector::detectDevices() {
    std::vector<std::shared_ptr<IUSBDevice>> devices;

    const std::string sysfsPath = "/sys/bus/usb/devices/";
    
    try {
        // Check if the directory exists
        if (!fs::exists(sysfsPath)) {
            return devices;
        }

        // Iterate through USB devices in sysfs
        for (const auto& entry : fs::directory_iterator(sysfsPath)) {
            if (!entry.is_directory()) {
                continue;
            }

            std::string devicePath = entry.path().string();
            std::string deviceName = entry.path().filename().string();

            // Skip USB controllers (e.g., usb1, usb2) and hubs
            // We want actual devices (format: bus-port.port...)
            if (deviceName.find("-") == std::string::npos) {
                continue;
            }

            // Read device speed
            std::string speedFile = devicePath + "/speed";
            std::string speedStr = readSysfsFile(speedFile);
            
            if (speedStr.empty()) {
                continue;
            }

            int speedMbps = 0;
            try {
                speedMbps = std::stoi(speedStr);
            } catch (...) {
                continue;
            }

            // USB 3.0 and above have speeds >= 5000 Mbps
            // USB 2.0: 480 Mbps
            // USB 1.1: 12 Mbps
            // USB 1.0: 1.5 Mbps
            bool isUSB3 = (speedMbps >= 5000);

            // Read product name
            std::string productFile = devicePath + "/product";
            std::string product = readSysfsFile(productFile);

            // Read manufacturer
            std::string manufacturerFile = devicePath + "/manufacturer";
            std::string manufacturer = readSysfsFile(manufacturerFile);

            // Build description
            std::string description;
            if (!manufacturer.empty() && !product.empty()) {
                description = manufacturer + " " + product;
            } else if (!product.empty()) {
                description = product;
            } else if (!manufacturer.empty()) {
                description = manufacturer;
            } else {
                description = "USB Device";
            }

            // Read idVendor and idProduct for device ID
            std::string vendorFile = devicePath + "/idVendor";
            std::string productIdFile = devicePath + "/idProduct";
            std::string vendor = readSysfsFile(vendorFile);
            std::string productId = readSysfsFile(productIdFile);

            std::string deviceId = deviceName;
            if (!vendor.empty() && !productId.empty()) {
                deviceId = vendor + ":" + productId + " (" + deviceName + ")";
            }

            auto device = std::make_shared<LinuxUSBDevice>(
                deviceId,
                description,
                isUSB3,
                speedMbps
            );

            devices.push_back(device);
        }
    } catch (const fs::filesystem_error& e) {
        // Handle filesystem errors silently
        // In production, you might want to log this
    }

    return devices;
}

#endif // !_WIN32
