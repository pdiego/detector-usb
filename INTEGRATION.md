# Guía de Integración

Este documento explica cómo integrar el código de USB Detector en tu proyecto existente.

## Opción 1: Incluir Código Fuente Directamente

### Estructura en tu Proyecto

```
tu-proyecto/
├── CMakeLists.txt
├── src/
│   └── main.cpp
└── external/
    └── usb-detector/
        ├── include/
        │   ├── IUSBDevice.h
        │   ├── IUSBDeviceDetector.h
        │   ├── USBDetectorFactory.h
        │   ├── WindowsUSBDetector.h
        │   └── LinuxUSBDetector.h
        └── src/
            ├── WindowsUSBDetector.cpp
            ├── LinuxUSBDetector.cpp
            └── USBDetectorFactory.cpp
```

### CMakeLists.txt de tu Proyecto

```cmake
cmake_minimum_required(VERSION 3.15)
project(MiProyecto)

set(CMAKE_CXX_STANDARD 17)

# Incluir directorio de headers de USB Detector
include_directories(external/usb-detector/include)

# Fuentes comunes de USB Detector
set(USB_DETECTOR_COMMON
    external/usb-detector/src/USBDetectorFactory.cpp
)

# Fuentes específicas de plataforma
if(WIN32)
    set(USB_DETECTOR_PLATFORM
        external/usb-detector/src/WindowsUSBDetector.cpp
    )
    set(USB_DETECTOR_LIBS setupapi)
else()
    set(USB_DETECTOR_PLATFORM
        external/usb-detector/src/LinuxUSBDetector.cpp
    )
    set(USB_DETECTOR_LIBS "")
endif()

# Tu ejecutable
add_executable(mi-app
    src/main.cpp
    ${USB_DETECTOR_COMMON}
    ${USB_DETECTOR_PLATFORM}
)

target_link_libraries(mi-app PRIVATE ${USB_DETECTOR_LIBS})
```

### Ejemplo de Uso en tu Código

```cpp
#include "USBDetectorFactory.h"
#include <iostream>

void verificarCamaraUSB() {
    auto detector = USBDetectorFactory::createDetector();
    auto devices = detector->detectDevices();
    
    for (const auto& device : devices) {
        if (device->getDescription().find("Camera") != std::string::npos) {
            if (device->isUSB3()) {
                std::cout << "Cámara USB 3.0 encontrada: " 
                          << device->getDescription() << "\n";
            } else {
                std::cout << "ADVERTENCIA: Cámara no es USB 3.0\n";
            }
        }
    }
}
```

## Opción 2: Crear una Librería Estática

### CMakeLists.txt para Librería

```cmake
# external/usb-detector/CMakeLists.txt
cmake_minimum_required(VERSION 3.15)
project(usb-detector-lib)

set(CMAKE_CXX_STANDARD 17)

# Fuentes comunes
set(USB_DETECTOR_SOURCES
    src/USBDetectorFactory.cpp
)

# Fuentes específicas de plataforma
if(WIN32)
    list(APPEND USB_DETECTOR_SOURCES src/WindowsUSBDetector.cpp)
    set(USB_DETECTOR_LIBS setupapi)
else()
    list(APPEND USB_DETECTOR_SOURCES src/LinuxUSBDetector.cpp)
    set(USB_DETECTOR_LIBS "")
endif()

# Crear librería estática
add_library(usb-detector STATIC ${USB_DETECTOR_SOURCES})

target_include_directories(usb-detector
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(usb-detector PUBLIC ${USB_DETECTOR_LIBS})
```

### CMakeLists.txt de tu Proyecto

```cmake
cmake_minimum_required(VERSION 3.15)
project(MiProyecto)

set(CMAKE_CXX_STANDARD 17)

# Añadir subdirectorio de USB Detector
add_subdirectory(external/usb-detector)

# Tu ejecutable
add_executable(mi-app src/main.cpp)

# Enlazar con la librería
target_link_libraries(mi-app PRIVATE usb-detector)
```

## Opción 3: Git Submodule

### Paso 1: Añadir como Submodule

```bash
cd tu-proyecto
git submodule add https://github.com/tu-usuario/usb-detector.git external/usb-detector
git submodule update --init --recursive
```

### Paso 2: CMakeLists.txt

```cmake
add_subdirectory(external/usb-detector)
target_link_libraries(tu-app PRIVATE usb-detector)
```

### Paso 3: Clonar Proyecto con Submodules

```bash
git clone --recursive https://github.com/tu-usuario/tu-proyecto.git
```

## Patrones de Uso Comunes

### 1. Verificar Dispositivo Específico

```cpp
#include "USBDetectorFactory.h"

bool isDeviceUSB3(const std::string& deviceName) {
    auto detector = USBDetectorFactory::createDetector();
    auto devices = detector->detectDevices();
    
    for (const auto& device : devices) {
        if (device->getDescription().find(deviceName) != std::string::npos) {
            return device->isUSB3();
        }
    }
    
    return false;
}

// Uso:
if (isDeviceUSB3("Camera")) {
    std::cout << "Cámara conectada por USB 3.0\n";
}
```

### 2. Listar Todos los Dispositivos USB 3.0

```cpp
#include "USBDetectorFactory.h"
#include <vector>
#include <string>

std::vector<std::string> getUSB3Devices() {
    std::vector<std::string> usb3Devices;
    
    auto detector = USBDetectorFactory::createDetector();
    auto devices = detector->detectDevices();
    
    for (const auto& device : devices) {
        if (device->isUSB3()) {
            usb3Devices.push_back(device->getDescription());
        }
    }
    
    return usb3Devices;
}
```

### 3. Validar Requisitos del Sistema

```cpp
#include "USBDetectorFactory.h"

class SystemValidator {
public:
    struct ValidationResult {
        bool hasUSB3Camera;
        bool hasUSB3Storage;
        std::string message;
    };
    
    ValidationResult validateSystem() {
        ValidationResult result{false, false, ""};
        
        auto detector = USBDetectorFactory::createDetector();
        auto devices = detector->detectDevices();
        
        for (const auto& device : devices) {
            std::string desc = device->getDescription();
            
            if (device->isUSB3()) {
                if (desc.find("Camera") != std::string::npos) {
                    result.hasUSB3Camera = true;
                }
                if (desc.find("Storage") != std::string::npos || 
                    desc.find("Mass") != std::string::npos) {
                    result.hasUSB3Storage = true;
                }
            }
        }
        
        if (!result.hasUSB3Camera) {
            result.message = "ADVERTENCIA: No se detectó cámara USB 3.0";
        }
        
        return result;
    }
};
```

### 4. Monitoreo en Tiempo Real (Polling)

```cpp
#include "USBDetectorFactory.h"
#include <thread>
#include <chrono>
#include <functional>

class USBMonitor {
public:
    using DeviceCallback = std::function<void(const std::string&, bool)>;
    
    USBMonitor(DeviceCallback callback) 
        : m_callback(callback)
        , m_running(false) {}
    
    void start() {
        m_running = true;
        m_thread = std::thread([this]() { monitorLoop(); });
    }
    
    void stop() {
        m_running = false;
        if (m_thread.joinable()) {
            m_thread.join();
        }
    }
    
private:
    void monitorLoop() {
        auto detector = USBDetectorFactory::createDetector();
        size_t previousDeviceCount = 0;
        
        while (m_running) {
            auto devices = detector->detectDevices();
            
            if (devices.size() != previousDeviceCount) {
                for (const auto& device : devices) {
                    m_callback(device->getDescription(), device->isUSB3());
                }
                previousDeviceCount = devices.size();
            }
            
            std::this_thread::sleep_for(std::chrono::seconds(2));
        }
    }
    
    DeviceCallback m_callback;
    bool m_running;
    std::thread m_thread;
};

// Uso:
USBMonitor monitor([](const std::string& name, bool isUSB3) {
    std::cout << "Dispositivo: " << name 
              << " - USB 3.0: " << (isUSB3 ? "Sí" : "No") << "\n";
});

monitor.start();
// ... hacer otras cosas ...
monitor.stop();
```

### 5. Integración con Sistema de Logging

```cpp
#include "USBDetectorFactory.h"
#include <spdlog/spdlog.h>

class USBLogger {
public:
    static void logUSBDevices() {
        auto detector = USBDetectorFactory::createDetector();
        auto devices = detector->detectDevices();
        
        spdlog::info("Escaneando dispositivos USB en {}", 
                     detector->getPlatformName());
        
        for (const auto& device : devices) {
            if (device->isUSB3()) {
                spdlog::info("USB 3.0: {} ({} Mbps)", 
                           device->getDescription(),
                           device->getSpeedMbps());
            } else {
                spdlog::warn("USB 2.0/1.x: {} ({} Mbps)", 
                           device->getDescription(),
                           device->getSpeedMbps());
            }
        }
    }
};
```

## Personalización Avanzada

### Extender IUSBDevice con Información Adicional

```cpp
// CustomUSBDevice.h
class CustomUSBDevice : public IUSBDevice {
public:
    // Métodos adicionales personalizados
    virtual std::string getVendorId() const = 0;
    virtual std::string getProductId() const = 0;
    virtual bool isRemovable() const = 0;
};
```

### Crear Detector Personalizado

```cpp
// CustomDetector.h
class CustomDetector : public IUSBDeviceDetector {
public:
    std::vector<std::shared_ptr<IUSBDevice>> detectDevices() override {
        // Tu implementación personalizada
        // Puede combinar Windows y Linux, o añadir filtros
    }
    
    std::string getPlatformName() const override {
        return "Custom Platform";
    }
};
```

### Factory con Opciones

```cpp
// CustomFactory.h
class CustomUSBDetectorFactory {
public:
    enum class DetectionMode {
        Fast,      // Escaneo rápido
        Deep,      // Escaneo profundo
        Cached     // Usar caché
    };
    
    static std::unique_ptr<IUSBDeviceDetector> createDetector(
        DetectionMode mode = DetectionMode::Fast
    ) {
        // Crear detector según modo y plataforma
        auto detector = USBDetectorFactory::createDetector();
        
        // Configurar según modo
        // ...
        
        return detector;
    }
};
```

## Consideraciones de Performance

### Caché de Dispositivos

```cpp
class CachedUSBDetector {
public:
    CachedUSBDetector(std::chrono::seconds cacheTime = std::chrono::seconds(5))
        : m_cacheTime(cacheTime) 
    {
        m_detector = USBDetectorFactory::createDetector();
    }
    
    std::vector<std::shared_ptr<IUSBDevice>> getDevices() {
        auto now = std::chrono::steady_clock::now();
        
        if (m_cachedDevices.empty() || 
            (now - m_lastScan) > m_cacheTime) {
            m_cachedDevices = m_detector->detectDevices();
            m_lastScan = now;
        }
        
        return m_cachedDevices;
    }
    
private:
    std::unique_ptr<IUSBDeviceDetector> m_detector;
    std::vector<std::shared_ptr<IUSBDevice>> m_cachedDevices;
    std::chrono::steady_clock::time_point m_lastScan;
    std::chrono::seconds m_cacheTime;
};
```

## Testing con USB Detector

### Mock para Unit Tests

```cpp
// MockUSBDetector.h
class MockUSBDetector : public IUSBDeviceDetector {
public:
    void addMockDevice(const std::string& id, 
                      const std::string& desc,
                      bool isUSB3) {
        m_mockDevices.push_back(
            std::make_shared<MockDevice>(id, desc, isUSB3)
        );
    }
    
    std::vector<std::shared_ptr<IUSBDevice>> detectDevices() override {
        return m_mockDevices;
    }
    
    std::string getPlatformName() const override {
        return "Mock";
    }
    
private:
    std::vector<std::shared_ptr<IUSBDevice>> m_mockDevices;
};

// Uso en tests:
TEST(USBTest, DetectUSB3Camera) {
    MockUSBDetector mock;
    mock.addMockDevice("cam1", "USB Camera", true);
    
    auto devices = mock.detectDevices();
    ASSERT_TRUE(devices[0]->isUSB3());
}
```

## Documentación Adicional

Para más información sobre:
- **Arquitectura**: Ver [ARCHITECTURE.md](ARCHITECTURE.md)
- **Compilación**: Ver [BUILD_GUIDE.md](BUILD_GUIDE.md)
- **Ejemplos completos**: Ver directorio `examples/` (si existe)

## Soporte

Si encuentras problemas al integrar este código:
1. Revisa que tu CMakeLists.txt incluya correctamente los paths
2. Verifica que la versión de C++ sea 17 o superior
3. Asegúrate de enlazar las librerías de plataforma correctas
