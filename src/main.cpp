#include "USBDetectorFactory.h"
#include "IUSBDeviceDetector.h"
#include "IUSBDevice.h"
#include <iostream>
#include <memory>
#include <vector>
#include <limits>

/**
 * @brief Display a header with a title
 */
void displayHeader(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n\n";
}

/**
 * @brief Display a list of USB devices with numbering
 */
void displayDevices(const std::vector<std::shared_ptr<IUSBDevice>>& devices) {
    if (devices.empty()) {
        std::cout << "No se encontraron dispositivos USB.\n";
        return;
    }

    std::cout << "Dispositivos USB encontrados:\n";
    for (size_t i = 0; i < devices.size(); ++i) {
        const auto& device = devices[i];
        std::cout << "  [" << (i + 1) << "] " 
                  << device->getDescription() 
                  << " (" << device->getSpeedMbps() << " Mbps)\n";
    }
    std::cout << "\n";
}

/**
 * @brief Get a valid device selection from the user
 */
int getUserSelection(int minValue, int maxValue) {
    int selection;
    
    while (true) {
        std::cout << "Ingrese el numero del dispositivo a verificar (" 
                  << minValue << "-" << maxValue << "): ";
        
        if (std::cin >> selection) {
            if (selection >= minValue && selection <= maxValue) {
                return selection;
            } else {
                std::cout << "Error: Numero fuera de rango.\n";
            }
        } else {
            std::cout << "Error: Entrada invalida.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

/**
 * @brief Display the USB 3.0 verification result
 */
void displayResult(const std::shared_ptr<IUSBDevice>& device) {
    std::cout << "\n----------------------------------------\n";
    std::cout << "Dispositivo: " << device->getDescription() << "\n";
    std::cout << "ID: " << device->getId() << "\n";
    std::cout << "Velocidad: " << device->getSpeedMbps() << " Mbps\n";
    std::cout << "----------------------------------------\n";
    
    if (device->isUSB3()) {
        std::cout << "*** Este dispositivo esta conectado mediante USB 3.0 o superior ***\n";
    } else {
        std::cout << "Este dispositivo NO esta conectado mediante USB 3.0\n";
        
        int speed = device->getSpeedMbps();
        if (speed == 480) {
            std::cout << "  (Conectado mediante USB 2.0)\n";
        } else if (speed == 12) {
            std::cout << "  (Conectado mediante USB 1.1)\n";
        } else if (speed <= 2) {
            std::cout << "  (Conectado mediante USB 1.0)\n";
        }
    }
    std::cout << "\n";
}

/**
 * @brief Main entry point
 * 
 * Demonstrates the Dependency Inversion Principle:
 * - Depends on abstractions (IUSBDeviceDetector, IUSBDevice)
 * - Does not know about concrete implementations
 * 
 * The factory pattern ensures the correct implementation
 * is used based on the platform.
 */
int main() {
    try {
        displayHeader("USB Device Detector");

        // Create the appropriate detector for this platform (Factory Pattern)
        auto detector = USBDetectorFactory::createDetector();
        
        std::cout << "Plataforma detectada: " << detector->getPlatformName() << "\n\n";

        // Detect USB devices
        std::cout << "Escaneando dispositivos USB...\n";
        auto devices = detector->detectDevices();

        // Display found devices
        displayDevices(devices);

        // If no devices found, exit
        if (devices.empty()) {
            std::cout << "Presione Enter para salir...";
            std::cin.get();
            return 0;
        }

        // Get user selection
        int selection = getUserSelection(1, static_cast<int>(devices.size()));
        
        // Get selected device (convert from 1-based to 0-based index)
        auto selectedDevice = devices[selection - 1];

        // Display result
        displayResult(selectedDevice);

        // Wait for user
        std::cout << "Presione Enter para salir...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
