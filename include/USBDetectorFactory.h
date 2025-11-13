#ifndef USBDETECTORFACTORY_H
#define USBDETECTORFACTORY_H

#include "IUSBDeviceDetector.h"
#include <memory>

/**
 * @brief Factory class for creating platform-specific USB detectors
 * 
 * This class implements the Factory Pattern to create the appropriate
 * detector implementation based on the current platform.
 * 
 * This allows us to avoid #ifdef in the main application code,
 * centralizing platform-specific logic in one place.
 */
class USBDetectorFactory {
public:
    /**
     * @brief Create a USB detector for the current platform
     * @return Unique pointer to the appropriate detector implementation
     */
    static std::unique_ptr<IUSBDeviceDetector> createDetector();

private:
    // Private constructor to prevent instantiation
    USBDetectorFactory() = delete;
};

#endif // USBDETECTORFACTORY_H
