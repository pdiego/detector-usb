#ifndef IUSBDEVICE_H
#define IUSBDEVICE_H

#include <string>

/**
 * @brief Interface representing a USB device
 * 
 * This interface follows the Interface Segregation Principle (ISP)
 * by providing only the essential information about a USB device.
 */
class IUSBDevice {
public:
    virtual ~IUSBDevice() = default;

    /**
     * @brief Get the device identifier
     * @return Unique identifier for the device
     */
    virtual std::string getId() const = 0;

    /**
     * @brief Get the device description
     * @return Human-readable description of the device
     */
    virtual std::string getDescription() const = 0;

    /**
     * @brief Check if device is connected via USB 3.0 or higher
     * @return true if USB 3.0+, false otherwise
     */
    virtual bool isUSB3() const = 0;

    /**
     * @brief Get the USB speed in Mbps
     * @return Speed in Megabits per second (e.g., 480 for USB 2.0, 5000 for USB 3.0)
     */
    virtual int getSpeedMbps() const = 0;
};

#endif // IUSBDEVICE_H
