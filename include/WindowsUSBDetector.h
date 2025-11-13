#ifndef WINDOWSUSBDETECTOR_H
#define WINDOWSUSBDETECTOR_H

#include "IUSBDeviceDetector.h"
#include "IUSBDevice.h"
#include <memory>
#include <vector>

/**
 * @brief Windows-specific implementation of USB device detection
 * 
 * Uses Windows Setup API (setupapi.h) to enumerate USB devices
 * and retrieve their descriptors.
 */
class WindowsUSBDetector : public IUSBDeviceDetector {
public:
    WindowsUSBDetector() = default;
    ~WindowsUSBDetector() override = default;

    /**
     * @brief Detect USB devices using Windows API
     * @return Vector of USB devices found
     */
    std::vector<std::shared_ptr<IUSBDevice>> detectDevices() override;

    /**
     * @brief Get platform name
     * @return "Windows"
     */
    std::string getPlatformName() const override;

private:
    /**
     * @brief Internal class representing a Windows USB device
     */
    class WindowsUSBDevice : public IUSBDevice {
    public:
        WindowsUSBDevice(const std::string& id, const std::string& desc, 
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
};

#endif // WINDOWSUSBDETECTOR_H
