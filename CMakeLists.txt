cmake_minimum_required(VERSION 3.15)

project(usb-detector 
    VERSION 1.0.0
    LANGUAGES CXX
    DESCRIPTION "Cross-platform USB 3.0 device detector")

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files common to all platforms
set(COMMON_SOURCES
    src/main.cpp
    src/USBDetectorFactory.cpp
)

# Platform-specific source files
if(WIN32)
    set(PLATFORM_SOURCES
        src/WindowsUSBDetector.cpp
    )
    # Windows-specific libraries
    set(PLATFORM_LIBRARIES
        setupapi
    )
else()
    set(PLATFORM_SOURCES
        src/LinuxUSBDetector.cpp
    )
    # Linux might need stdc++fs for older compilers
    # For GCC < 9, uncomment the following:
    # set(PLATFORM_LIBRARIES stdc++fs)
    set(PLATFORM_LIBRARIES "")
endif()

# Create executable
add_executable(${PROJECT_NAME}
    ${COMMON_SOURCES}
    ${PLATFORM_SOURCES}
)

# Link platform-specific libraries
if(PLATFORM_LIBRARIES)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${PLATFORM_LIBRARIES})
endif()

# Compiler warnings
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE 
        -Wall 
        -Wextra 
        -Wpedantic
    )
endif()

# Enable position independent code
set_target_properties(${PROJECT_NAME} PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# Installation rules (optional)
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

# Print configuration summary
message(STATUS "")
message(STATUS "=== Configuration Summary ===")
message(STATUS "Project: ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "Platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
if(WIN32)
    message(STATUS "Platform Sources: Windows USB Detector")
else()
    message(STATUS "Platform Sources: Linux USB Detector")
endif()
message(STATUS "=============================")
message(STATUS "")
