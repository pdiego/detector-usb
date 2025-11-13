#ifndef IUSBDEVICEDETECTOR_H
#define IUSBDEVICEDETECTOR_H

#include "IUSBDevice.h"
#include <vector>
#include <memory>

/**
 * @brief Interface for USB device detection
 * 
 * This interface follows the Strategy Pattern, allowing different
 * detection strategies for different platforms.
 * 
 * It also demonstrates the Dependency Inversion Principle (DIP):
 * high-level code depends on this abstraction, not concrete implementations.
 */
class IUSBDeviceDetector {
public:
    virtual ~IUSBDeviceDetector() = default;

    /**
     * @brief Scan and retrieve all USB devices connected to the system
     * @return Vector of shared pointers to USB devices
     */
    virtual std::vector<std::shared_ptr<IUSBDevice>> detectDevices() = 0;

    /**
     * @brief Get the name of the platform/implementation
     * @return Platform name (e.g., "Windows", "Linux")
     */
    virtual std::string getPlatformName() const = 0;
};

#endif // IUSBDEVICEDETECTOR_H
