# USB Device Detector

## Descripción del Proyecto

Aplicación multiplataforma (Windows/Linux) para detectar dispositivos USB y verificar si están conectados mediante USB 3.0 o superior.

### Características

- ✅ Multiplataforma: Windows y Linux
- ✅ Sin librerías externas (solo API nativa del SO)
- ✅ Arquitectura limpia siguiendo principios SOLID
- ✅ Patrones de diseño: Factory, Strategy, Dependency Inversion
- ✅ Sin uso de `#ifdef` en la lógica de negocio
- ✅ CMake para gestión de compilación

### Arquitectura

```
┌─────────────────────────────────────────┐
│              main.cpp                   │
│  (Orquestación y presentación)          │
└────────────────┬────────────────────────┘
                 │
                 ▼
┌─────────────────────────────────────────┐
│      USBDetectorFactory                 │
│  (Crea detector según plataforma)       │
└────────────────┬────────────────────────┘
                 │
                 ▼
┌─────────────────────────────────────────┐
│      IUSBDeviceDetector                 │
│  (Interfaz abstracta)                   │
└────────────────┬────────────────────────┘
                 │
        ┌────────┴────────┐
        ▼                 ▼
┌──────────────┐   ┌──────────────┐
│Windows       │   │Linux         │
│USBDetector   │   │USBDetector   │
└──────────────┘   └──────────────┘
```

### Patrones de Diseño Utilizados

1. **Factory Pattern**: `USBDetectorFactory` crea la implementación correcta según la plataforma
2. **Strategy Pattern**: Diferentes estrategias de detección para cada SO
3. **Dependency Inversion**: `main` depende de abstracciones (`IUSBDeviceDetector`), no de implementaciones concretas
4. **Interface Segregation**: Interfaces pequeñas y específicas (`IUSBDevice`, `IUSBDeviceDetector`)

## Compilación

### Requisitos Previos

- **CMake** 3.15 o superior
- **Compilador C++17** o superior
  - Windows: MSVC 2019+, MinGW-w64, o Clang
  - Linux: GCC 7+, Clang 5+

### Windows

#### Visual Studio

```bash
# Crear directorio de build
mkdir build
cd build

# Generar proyecto Visual Studio
cmake ..

# Compilar
cmake --build . --config Release

# Ejecutar
.\Release\usb-detector.exe
```

#### MinGW

```bash
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
.\usb-detector.exe
```

### Linux

```bash
# Crear directorio de build
mkdir build
cd build

# Generar Makefiles
cmake ..

# Compilar
make

# Ejecutar
./usb-detector
```

## Uso

### Ejemplo de Ejecución

```bash
$ ./usb-detector

=== USB Device Detector ===

Dispositivos USB encontrados:
  [1] Bus 001 Device 003: USB Mass Storage
  [2] Bus 001 Device 004: USB Camera
  [3] Bus 002 Device 002: USB Keyboard

Ingrese el número del dispositivo a verificar (1-3): 2

Verificando dispositivo: USB Camera
Resultado: Este dispositivo está conectado mediante USB 3.0 ✓
```

## Estructura del Proyecto

```
usb-detector/
├── CMakeLists.txt              # Configuración de CMake
├── README.md                   # Este archivo
├── include/                    # Headers públicos
│   ├── IUSBDevice.h           # Interfaz de dispositivo USB
│   ├── IUSBDeviceDetector.h   # Interfaz de detector
│   ├── USBDetectorFactory.h   # Factory para crear detectores
│   ├── WindowsUSBDetector.h   # Implementación Windows
│   └── LinuxUSBDetector.h     # Implementación Linux
└── src/                        # Implementaciones
    ├── WindowsUSBDetector.cpp # Código específico de Windows
    ├── LinuxUSBDetector.cpp   # Código específico de Linux
    ├── USBDetectorFactory.cpp # Lógica del factory
    └── main.cpp               # Punto de entrada
```

## Principios SOLID Aplicados

### Single Responsibility Principle (SRP)
- Cada clase tiene una única responsabilidad
- `USBDetectorFactory`: Solo crear detectores
- `WindowsUSBDetector`/`LinuxUSBDetector`: Solo detectar en su plataforma
- `main`: Solo orquestación y presentación

### Open/Closed Principle (OCP)
- Abierto para extensión: Puedes añadir nuevas plataformas implementando `IUSBDeviceDetector`
- Cerrado para modificación: No necesitas cambiar código existente

### Liskov Substitution Principle (LSP)
- Las implementaciones (`WindowsUSBDetector`, `LinuxUSBDetector`) son intercambiables
- El cliente (`main`) no necesita conocer la implementación específica

### Interface Segregation Principle (ISP)
- Interfaces pequeñas y específicas
- `IUSBDevice`: Solo información del dispositivo
- `IUSBDeviceDetector`: Solo operaciones de detección

### Dependency Inversion Principle (DIP)
- Los módulos de alto nivel (`main`) dependen de abstracciones (`IUSBDeviceDetector`)
- Los módulos de bajo nivel implementan las abstracciones

## Detalles Técnicos

### Windows
Utiliza la API de Setup (setupapi.h) para enumerar dispositivos USB y obtener sus descriptores.

### Linux
Lee información directamente desde sysfs (`/sys/bus/usb/devices/`) para obtener velocidad y detalles de dispositivos.

### Detección USB 3.0
- **Windows**: Verifica el descriptor `bcdUSB >= 0x0300`
- **Linux**: Lee el archivo `speed` y verifica valores >= 5000 Mbps

## Licencia

Este proyecto es de ejemplo educativo para demostrar buenas prácticas de programación.

## Autor

Desarrollado como ejemplo de arquitectura limpia y multiplataforma.
