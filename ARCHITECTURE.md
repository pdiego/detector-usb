# Arquitectura del Proyecto USB Detector

## Visión General

Este documento describe la arquitectura del proyecto USB Detector, explicando cómo se aplican los principios SOLID y los patrones de diseño utilizados.

## Diagrama de Clases

```
┌─────────────────────────────────────────────────────────────┐
│                          main.cpp                           │
│  ┌────────────────────────────────────────────────────┐     │
│  │ - displayHeader()                                  │     │
│  │ - displayDevices()                                 │     │
│  │ - getUserSelection()                               │     │
│  │ - displayResult()                                  │     │
│  │ - main()                                           │     │
│  └────────────────────────────────────────────────────┘     │
└────────────────────────┬────────────────────────────────────┘
                         │ uses
                         ▼
┌─────────────────────────────────────────────────────────────┐
│              USBDetectorFactory                             │
│  ┌────────────────────────────────────────────────────┐     │
│  │ + createDetector(): unique_ptr<IUSBDeviceDetector>│     │
│  └────────────────────────────────────────────────────┘     │
└────────────────────────┬────────────────────────────────────┘
                         │ creates
                         ▼
┌─────────────────────────────────────────────────────────────┐
│            «interface» IUSBDeviceDetector                   │
│  ┌────────────────────────────────────────────────────┐     │
│  │ + detectDevices(): vector<shared_ptr<IUSBDevice>>  │     │
│  │ + getPlatformName(): string                        │     │
│  └────────────────────────────────────────────────────┘     │
└────────────────────────┬────────────────────────────────────┘
                         │ implements
            ┌────────────┴────────────┐
            ▼                         ▼
┌─────────────────────┐   ┌─────────────────────┐
│WindowsUSBDetector   │   │LinuxUSBDetector     │
│  ┌────────────────┐ │   │  ┌────────────────┐ │
│  │Windows USB API │ │   │  │sysfs reading   │ │
│  └────────────────┘ │   │  └────────────────┘ │
└─────────────────────┘   └─────────────────────┘
            │                         │
            │ returns                 │ returns
            └────────────┬────────────┘
                         ▼
┌─────────────────────────────────────────────────────────────┐
│               «interface» IUSBDevice                        │
│  ┌────────────────────────────────────────────────────┐     │
│  │ + getId(): string                                  │     │
│  │ + getDescription(): string                         │     │
│  │ + isUSB3(): bool                                   │     │
│  │ + getSpeedMbps(): int                              │     │
│  └────────────────────────────────────────────────────┘     │
└─────────────────────────────────────────────────────────────┘
```

## Principios SOLID

### 1. Single Responsibility Principle (SRP)

Cada clase tiene una única razón para cambiar:

- **IUSBDevice**: Representa la información de un dispositivo USB
- **IUSBDeviceDetector**: Define el contrato para detectar dispositivos
- **WindowsUSBDetector/LinuxUSBDetector**: Implementa la detección específica de cada plataforma
- **USBDetectorFactory**: Crea el detector apropiado
- **main.cpp**: Orquesta la interacción con el usuario

### 2. Open/Closed Principle (OCP)

El sistema está:
- **Abierto para extensión**: Puedes añadir soporte para nuevas plataformas (macOS, FreeBSD) implementando `IUSBDeviceDetector`
- **Cerrado para modificación**: No necesitas modificar el código existente

Ejemplo de extensión:
```cpp
class MacOSUSBDetector : public IUSBDeviceDetector {
    // Implementación específica de macOS
};

// En USBDetectorFactory.cpp:
#ifdef __APPLE__
    return std::make_unique<MacOSUSBDetector>();
#endif
```

### 3. Liskov Substitution Principle (LSP)

Todas las implementaciones de `IUSBDeviceDetector` son completamente intercambiables:

```cpp
// El main no necesita saber qué implementación tiene
auto detector = USBDetectorFactory::createDetector();
auto devices = detector->detectDevices(); // Funciona con cualquier implementación
```

### 4. Interface Segregation Principle (ISP)

Las interfaces son pequeñas y específicas:

- **IUSBDevice**: Solo métodos relacionados con información del dispositivo
- **IUSBDeviceDetector**: Solo métodos relacionados con detección

No hay una interfaz monolítica que fuerce a implementar métodos innecesarios.

### 5. Dependency Inversion Principle (DIP)

Los módulos de alto nivel dependen de abstracciones:

```cpp
// main.cpp depende de IUSBDeviceDetector, no de implementaciones concretas
std::unique_ptr<IUSBDeviceDetector> detector = USBDetectorFactory::createDetector();

// main.cpp trabaja con IUSBDevice, no con implementaciones concretas
std::vector<std::shared_ptr<IUSBDevice>> devices = detector->detectDevices();
```

## Patrones de Diseño

### Factory Pattern

**Propósito**: Encapsular la lógica de creación de objetos

**Implementación**: `USBDetectorFactory`

```cpp
class USBDetectorFactory {
public:
    static std::unique_ptr<IUSBDeviceDetector> createDetector();
};
```

**Ventajas**:
- Centraliza la lógica de selección de plataforma
- El cliente no necesita conocer las implementaciones concretas
- Único lugar donde aparece `#ifdef`

### Strategy Pattern

**Propósito**: Define una familia de algoritmos intercambiables

**Implementación**: `IUSBDeviceDetector` con múltiples estrategias

```cpp
// Estrategia Windows
class WindowsUSBDetector : public IUSBDeviceDetector { ... }

// Estrategia Linux
class LinuxUSBDetector : public IUSBDeviceDetector { ... }
```

**Ventajas**:
- Permite cambiar el algoritmo de detección en tiempo de compilación
- Cada estrategia encapsula su complejidad específica

### Template Method (Implícito)

Aunque no hay una clase base abstracta con template method explícito, el flujo de `main.cpp` actúa como un template:

1. Crear detector
2. Detectar dispositivos
3. Mostrar dispositivos
4. Obtener selección del usuario
5. Verificar y mostrar resultado

Este flujo es independiente de la plataforma.

## Flujo de Ejecución

```
1. main()
   ├─> USBDetectorFactory::createDetector()
   │   └─> Retorna WindowsUSBDetector o LinuxUSBDetector
   │
   ├─> detector->detectDevices()
   │   ├─> [Windows] Usa SetupAPI
   │   └─> [Linux] Lee /sys/bus/usb/devices/
   │
   ├─> displayDevices(devices)
   │
   ├─> getUserSelection()
   │
   └─> displayResult(selectedDevice)
       └─> device->isUSB3()
```

## Detalles de Implementación

### Windows: SetupAPI

```cpp
HDEVINFO deviceInfoSet = SetupDiGetClassDevs(
    &GUID_DEVINTERFACE_USB_DEVICE,
    NULL,
    NULL,
    DIGCF_PRESENT | DIGCF_DEVICEINTERFACE
);
```

**Proceso**:
1. Obtener conjunto de información de dispositivos USB
2. Enumerar cada dispositivo
3. Leer propiedades del registro
4. Determinar velocidad USB

### Linux: sysfs

```cpp
for (const auto& entry : fs::directory_iterator("/sys/bus/usb/devices/")) {
    std::string speed = readSysfsFile(devicePath + "/speed");
    // ...
}
```

**Proceso**:
1. Iterar por `/sys/bus/usb/devices/`
2. Leer archivo `speed` (en Mbps)
3. Leer `product`, `manufacturer`, `idVendor`, `idProduct`
4. Construir objeto USB device

## Velocidades USB

| Versión    | Velocidad   | Valor en Mbps |
|------------|-------------|---------------|
| USB 1.0    | Low Speed   | 1.5           |
| USB 1.1    | Full Speed  | 12            |
| USB 2.0    | High Speed  | 480           |
| USB 3.0    | SuperSpeed  | 5000          |
| USB 3.1    | SuperSpeed+ | 10000         |
| USB 3.2    | SuperSpeed+ | 20000         |

**Criterio de detección**: `speedMbps >= 5000` → USB 3.0+

## Extensibilidad

### Añadir Nueva Plataforma (macOS)

1. **Crear header**:
```cpp
// include/MacOSUSBDetector.h
class MacOSUSBDetector : public IUSBDeviceDetector { ... };
```

2. **Implementar**:
```cpp
// src/MacOSUSBDetector.cpp
std::vector<std::shared_ptr<IUSBDevice>> MacOSUSBDetector::detectDevices() {
    // Usar IOKit framework
}
```

3. **Actualizar factory**:
```cpp
// src/USBDetectorFactory.cpp
#ifdef __APPLE__
    return std::make_unique<MacOSUSBDetector>();
#endif
```

4. **Actualizar CMake**:
```cmake
if(APPLE)
    set(PLATFORM_SOURCES src/MacOSUSBDetector.cpp)
    set(PLATFORM_LIBRARIES "-framework IOKit")
endif()
```

### Añadir Funcionalidad (e.g., desconectar dispositivo)

1. **Extender interfaz**:
```cpp
class IUSBDeviceDetector {
    virtual bool disconnectDevice(const std::string& id) = 0;
};
```

2. **Implementar en cada plataforma**
3. **No afecta al código cliente existente**

## Testing

### Estructura Recomendada

```
tests/
├── MockUSBDetector.h          # Mock para unit tests
├── test_usb_device.cpp        # Tests de IUSBDevice
├── test_detector_windows.cpp  # Tests específicos de Windows
├── test_detector_linux.cpp    # Tests específicos de Linux
└── test_factory.cpp           # Tests del factory
```

### Ejemplo de Mock

```cpp
class MockUSBDetector : public IUSBDeviceDetector {
public:
    std::vector<std::shared_ptr<IUSBDevice>> detectDevices() override {
        // Retornar dispositivos de prueba
    }
};
```

## Métricas de Calidad

- **Acoplamiento**: Bajo (clases dependen de interfaces)
- **Cohesión**: Alta (cada clase tiene una responsabilidad clara)
- **Complejidad ciclomática**: Baja (<10 en todas las funciones)
- **Cobertura de principios SOLID**: 100%

## Conclusiones

Esta arquitectura proporciona:

✅ **Mantenibilidad**: Fácil de entender y modificar
✅ **Testabilidad**: Interfaces permiten fácil mocking
✅ **Extensibilidad**: Añadir plataformas sin modificar código existente
✅ **Portabilidad**: Lógica de negocio independiente de la plataforma
✅ **Claridad**: Separación clara de responsabilidades

El diseño es escalable y puede ser usado como base para proyectos más complejos.
