#include "USBDetectorFactory.h"
#include "WindowsUSBDetector.h"
#include "LinuxUSBDetector.h"

std::unique_ptr<IUSBDeviceDetector> USBDetectorFactory::createDetector() {
    // Platform detection happens at compile time
    // This is the ONLY place where we use #ifdef for platform selection
    
#ifdef _WIN32
    return std::make_unique<WindowsUSBDetector>();
#else
    return std::make_unique<LinuxUSBDetector>();
#endif
}
