# Guía Detallada de Compilación

## Índice

1. [Requisitos del Sistema](#requisitos-del-sistema)
2. [Compilación en Windows](#compilación-en-windows)
3. [Compilación en Linux](#compilación-en-linux)
4. [Resolución de Problemas](#resolución-de-problemas)
5. [Verificación de la Compilación](#verificación-de-la-compilación)

## Requisitos del Sistema

### Windows

- **Sistema Operativo**: Windows 10 o superior
- **CMake**: 3.15+
- **Compilador** (uno de los siguientes):
  - Visual Studio 2019 o superior (con C++ Desktop Development)
  - MinGW-w64 8.1.0+
  - Clang 10+

### Linux

- **Sistema Operativo**: Distribución Linux moderna (Ubuntu 18.04+, Fedora 30+, etc.)
- **CMake**: 3.15+
- **Compilador** (uno de los siguientes):
  - GCC 7+
  - Clang 5+
- **Dependencias del sistema**:
  ```bash
  # No se requieren librerías externas
  # Solo herramientas estándar de desarrollo
  ```

## Compilación en Windows

### Opción 1: Visual Studio (Recomendado)

#### Paso 1: Verificar requisitos

```powershell
# Verificar CMake
cmake --version

# Verificar Visual Studio
# Abrir "Developer Command Prompt for VS"
cl
```

#### Paso 2: Clonar/Descargar proyecto

```powershell
cd C:\Projects
# Si tienes el proyecto en esta ubicación
cd usb-detector
```

#### Paso 3: Configurar proyecto

```powershell
# Crear directorio de build
mkdir build
cd build

# Generar proyecto de Visual Studio
cmake .. -G "Visual Studio 16 2019" -A x64

# O para Visual Studio 2022:
cmake .. -G "Visual Studio 17 2022" -A x64
```

#### Paso 4: Compilar

**Opción A - Desde línea de comandos:**
```powershell
cmake --build . --config Release
```

**Opción B - Desde Visual Studio:**
1. Abrir `usb-detector.sln` en Visual Studio
2. Seleccionar configuración "Release"
3. Build → Build Solution (F7)

#### Paso 5: Ejecutar

```powershell
.\Release\usb-detector.exe
```

### Opción 2: MinGW-w64

#### Paso 1: Instalar MinGW-w64

Descargar desde: https://www.mingw-w64.org/

#### Paso 2: Configurar PATH

```powershell
# Añadir MinGW al PATH (ejemplo)
$env:Path += ";C:\mingw64\bin"
```

#### Paso 3: Compilar

```powershell
mkdir build
cd build

cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

#### Paso 4: Ejecutar

```powershell
.\usb-detector.exe
```

### Opción 3: Ninja (Build rápido)

#### Paso 1: Instalar Ninja

```powershell
# Con Chocolatey
choco install ninja

# O descargar desde: https://ninja-build.org/
```

#### Paso 2: Compilar

```powershell
mkdir build
cd build

cmake .. -G "Ninja" -DCMAKE_BUILD_TYPE=Release
ninja
```

## Compilación en Linux

### Ubuntu/Debian

#### Paso 1: Instalar herramientas de desarrollo

```bash
sudo apt update
sudo apt install build-essential cmake git
```

#### Paso 2: Verificar instalación

```bash
gcc --version
cmake --version
```

#### Paso 3: Compilar

```bash
# Navegar al directorio del proyecto
cd ~/usb-detector

# Crear directorio de build
mkdir build
cd build

# Configurar con CMake
cmake .. -DCMAKE_BUILD_TYPE=Release

# Compilar
make -j$(nproc)

# O usar cmake directamente:
cmake --build . -j$(nproc)
```

#### Paso 4: Ejecutar

```bash
./usb-detector
```

### Fedora/RHEL/CentOS

#### Paso 1: Instalar herramientas

```bash
sudo dnf install gcc gcc-c++ cmake make
```

#### Paso 2: Compilar

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

### Arch Linux

#### Paso 1: Instalar herramientas

```bash
sudo pacman -S base-devel cmake
```

#### Paso 2: Compilar

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

## Compilación con Clang

### Windows

```powershell
mkdir build && cd build
cmake .. -G "Ninja" -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Release
ninja
```

### Linux

```bash
mkdir build && cd build
cmake .. -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

## Configuraciones de Build

### Debug Build

```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .
```

Características:
- Símbolos de depuración incluidos
- Sin optimizaciones
- Más lento pero más fácil de depurar

### Release Build (Recomendado para producción)

```bash
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

Características:
- Optimizaciones máximas
- Sin símbolos de depuración
- Ejecutable más pequeño y rápido

### RelWithDebInfo Build

```bash
cmake .. -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build .
```

Características:
- Optimizaciones activadas
- Símbolos de depuración incluidos
- Buen compromiso para debugging en producción

## Compilación Cruzada

### Compilar para Windows desde Linux (MinGW)

```bash
sudo apt install mingw-w64

mkdir build-windows && cd build-windows

cmake .. \
    -DCMAKE_TOOLCHAIN_FILE=../toolchain-mingw.cmake \
    -DCMAKE_BUILD_TYPE=Release

make -j$(nproc)
```

**toolchain-mingw.cmake:**
```cmake
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_C_COMPILER x86_64-w64-mingw32-gcc)
set(CMAKE_CXX_COMPILER x86_64-w64-mingw32-g++)
set(CMAKE_RC_COMPILER x86_64-w64-mingw32-windres)
```

## Resolución de Problemas

### Windows

#### Error: "CMake no encontrado"

```powershell
# Añadir CMake al PATH
$env:Path += ";C:\Program Files\CMake\bin"
```

#### Error: "Cannot find setupapi.lib"

**Solución**: Instalar Windows SDK desde Visual Studio Installer

#### Error: Compilación lenta

**Solución**: Usar Ninja en lugar de MSBuild
```powershell
cmake .. -G "Ninja"
ninja
```

### Linux

#### Error: "Permission denied" al ejecutar

```bash
chmod +x ./usb-detector
./usb-detector
```

#### Error: "No se pueden leer dispositivos USB"

**Causa**: Permisos insuficientes para leer `/sys/bus/usb/devices/`

**Solución**: Ejecutar con sudo (solo para pruebas)
```bash
sudo ./usb-detector
```

**Solución permanente**: Añadir usuario al grupo apropiado
```bash
sudo usermod -a -G plugdev $USER
# Cerrar sesión y volver a iniciar
```

#### Error: "filesystem not found"

**Causa**: Compilador antiguo sin soporte completo de C++17

**Solución 1**: Actualizar compilador
```bash
# Ubuntu
sudo apt install gcc-9 g++-9
sudo update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-9 90
sudo update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-9 90
```

**Solución 2**: Enlazar con stdc++fs
```cmake
# En CMakeLists.txt, descomentar:
set(PLATFORM_LIBRARIES stdc++fs)
```

## Verificación de la Compilación

### Verificar ejecutable

```bash
# Linux
file ./usb-detector
ldd ./usb-detector  # Ver dependencias

# Windows
dumpbin /dependents usb-detector.exe
```

### Ejecutar tests básicos

```bash
# Listar dispositivos (debería ejecutarse sin errores)
./usb-detector

# Verificar que detecta la plataforma correcta
./usb-detector | grep "Plataforma"
```

### Verificar que no hay fugas de memoria (Linux)

```bash
# Instalar valgrind
sudo apt install valgrind

# Ejecutar con valgrind
valgrind --leak-check=full ./usb-detector
```

## Instalación del Sistema

### Linux

```bash
cd build
sudo cmake --install .

# El binario se instalará en /usr/local/bin/
usb-detector
```

### Windows

```powershell
cd build
cmake --install . --prefix "C:\Program Files\USBDetector"

# Añadir al PATH si es necesario
```

## Limpieza

```bash
# Limpiar build
rm -rf build/

# Limpiar todo (incluyendo CMake cache)
git clean -fdx  # Si usas git

# O manualmente:
rm -rf build/ CMakeFiles/ CMakeCache.txt
```

## Perfiles de Compilación Personalizados

### Compilación con sanitizers (detección de errores)

```bash
mkdir build-sanitize && cd build-sanitize

cmake .. \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_CXX_FLAGS="-fsanitize=address -fsanitize=undefined"

make -j$(nproc)
```

### Compilación optimizada para tamaño

```bash
cmake .. \
    -DCMAKE_BUILD_TYPE=MinSizeRel \
    -DCMAKE_CXX_FLAGS="-Os"

make -j$(nproc)
strip usb-detector  # Eliminar símbolos
```

## Scripts de Automatización

### Script de build para Linux

**build.sh:**
```bash
#!/bin/bash
set -e

BUILD_TYPE=${1:-Release}

echo "Building usb-detector in $BUILD_TYPE mode..."

rm -rf build
mkdir build
cd build

cmake .. -DCMAKE_BUILD_TYPE=$BUILD_TYPE
make -j$(nproc)

echo "Build complete! Executable: $(pwd)/usb-detector"
```

Uso:
```bash
chmod +x build.sh
./build.sh Release
```

### Script de build para Windows

**build.bat:**
```batch
@echo off
set BUILD_TYPE=%1
if "%BUILD_TYPE%"=="" set BUILD_TYPE=Release

echo Building usb-detector in %BUILD_TYPE% mode...

if exist build rmdir /s /q build
mkdir build
cd build

cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config %BUILD_TYPE%

echo Build complete!
```

Uso:
```batch
build.bat Release
```

## Resumen de Comandos Rápidos

### Linux - Build rápido
```bash
mkdir build && cd build && cmake .. -DCMAKE_BUILD_TYPE=Release && make -j$(nproc) && ./usb-detector
```

### Windows - Build rápido (Visual Studio)
```powershell
mkdir build; cd build; cmake ..; cmake --build . --config Release; .\Release\usb-detector.exe
```

### Windows - Build rápido (MinGW)
```powershell
mkdir build; cd build; cmake .. -G "MinGW Makefiles"; cmake --build .; .\usb-detector.exe
```
