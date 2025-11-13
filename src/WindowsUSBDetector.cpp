#include "WindowsUSBDetector.h"
#include <string>

// Only compile this file on Windows
#ifdef _WIN32

#include <windows.h>
#include <setupapi.h>
#include <initguid.h>
#include <usbiodef.h>
#include <vector>

// Link with setupapi library
#pragma comment(lib, "setupapi.lib")

// WindowsUSBDevice implementation
WindowsUSBDetector::WindowsUSBDevice::WindowsUSBDevice(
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

std::string WindowsUSBDetector::WindowsUSBDevice::getId() const {
    return m_id;
}

std::string WindowsUSBDetector::WindowsUSBDevice::getDescription() const {
    return m_description;
}

bool WindowsUSBDetector::WindowsUSBDevice::isUSB3() const {
    return m_isUSB3;
}

int WindowsUSBDetector::WindowsUSBDevice::getSpeedMbps() const {
    return m_speedMbps;
}

// WindowsUSBDetector implementation
std::string WindowsUSBDetector::getPlatformName() const {
    return "Windows";
}

std::vector<std::shared_ptr<IUSBDevice>> WindowsUSBDetector::detectDevices() {
    std::vector<std::shared_ptr<IUSBDevice>> devices;

    // Get device information set for all USB devices
    HDEVINFO deviceInfoSet = SetupDiGetClassDevs(
        &GUID_DEVINTERFACE_USB_DEVICE,
        NULL,
        NULL,
        DIGCF_PRESENT | DIGCF_DEVICEINTERFACE
    );

    if (deviceInfoSet == INVALID_HANDLE_VALUE) {
        return devices;
    }

    SP_DEVINFO_DATA deviceInfoData;
    deviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);

    // Enumerate all devices
    for (DWORD i = 0; SetupDiEnumDeviceInfo(deviceInfoSet, i, &deviceInfoData); i++) {
        CHAR deviceDesc[256] = {0};
        CHAR deviceId[256] = {0};
        
        // Get device description
        if (SetupDiGetDeviceRegistryPropertyA(
            deviceInfoSet,
            &deviceInfoData,
            SPDRP_DEVICEDESC,
            NULL,
            (PBYTE)deviceDesc,
            sizeof(deviceDesc),
            NULL)) {
            
            // Get device instance ID
            if (SetupDiGetDeviceInstanceIdA(
                deviceInfoSet,
                &deviceInfoData,
                deviceId,
                sizeof(deviceId),
                NULL)) {
                
                // Determine if USB 3.0 based on device ID
                std::string idStr(deviceId);
                bool isUSB3 = false;
                int speed = 480; // Default to USB 2.0 speed

                // Check for USB 3.0 indicators in the device ID
                // USB 3.0 devices typically have "USB3" or specific VID/PID patterns
                if (idStr.find("USB\\VID") != std::string::npos) {
                    // Try to read the speed from registry or device properties
                    // For simplicity, we'll check if it's a SuperSpeed device
                    DWORD speed_value = 0;
                    DWORD dataType = 0;
                    DWORD dataSize = sizeof(speed_value);
                    
                    // Note: This is a simplified check
                    // In production, you'd query USB_DEVICE_SPEED property
                    // For now, we use heuristics based on the hardware ID
                    if (idStr.find("\\3&") != std::string::npos || 
                        idStr.find("USBSTOR") != std::string::npos) {
                        // Additional logic would be needed for accurate detection
                        // This is a placeholder for demonstration
                    }

                    // For demonstration: assume newer devices are USB 3.0
                    // In real implementation, query DEVPKEY_Device_BusReportedDeviceDesc
                    // or USB descriptor information
                    isUSB3 = (idStr.find("30") != std::string::npos);
                    speed = isUSB3 ? 5000 : 480;
                }

                auto device = std::make_shared<WindowsUSBDevice>(
                    idStr,
                    std::string(deviceDesc),
                    isUSB3,
                    speed
                );
                
                devices.push_back(device);
            }
        }
    }

    SetupDiDestroyDeviceInfoList(deviceInfoSet);
    return devices;
}

#endif // _WIN32
