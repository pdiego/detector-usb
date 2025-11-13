#ifndef LINUXUSBDETECTOR_H
#define LINUXUSBDETECTOR_H

#include "IUSBDeviceDetector.h"
#include "IUSBDevice.h"
#include <memory>
#include <vector>

/**
 * @brief Linux-specific implementation of USB device detection
 * 
 * Reads device information from sysfs (/sys/bus/usb/devices/)
 * to enumerate USB devices and their properties.
 */
class LinuxUSBDetector : public IUSBDeviceDetector {
public:
    LinuxUSBDetector() = default;
    ~LinuxUSBDetector() override = default;

    /**
     * @brief Detect USB devices by reading from sysfs
     * @return Vector of USB devices found
     */
    std::vector<std::shared_ptr<IUSBDevice>> detectDevices() override;

    /**
     * @brief Get platform name
     * @return "Linux"
     */
    std::string getPlatformName() const override;

private:
    /**
     * @brief Internal class representing a Linux USB device
     */
    class LinuxUSBDevice : public IUSBDevice {
    public:
        LinuxUSBDevice(const std::string& id, const std::string& desc, 
                      bool usb3, int speed);

        std::string getId() const override;
        std::string getDescription() const override;
        bool isUSB3() const override;
        int getSpeedMbps() const override;

    private:
        std::string m_id;
        std::string m_description;
        bool m_isUSB3;
        int m_speedMbps;
    };

    /**
     * @brief Read a value from a sysfs file
     * @param path Full path to the sysfs file
     * @return Content of the file, or empty string if error
     */
    std::string readSysfsFile(const std::string& path) const;
};

#endif // LINUXUSBDETECTOR_H
