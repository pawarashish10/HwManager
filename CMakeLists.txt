cmake_minimum_required(VERSION 3.16)

# Project info
project(HardwareManager VERSION 1.0 LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${PROJECT_SOURCE_DIR}/include)

set(SOURCES
    src/main.cpp
    src/app/app.cpp
    src/cmdParser/cmdParser.cpp
    src/chip/chip.cpp
    src/Logger/logger.cpp
    src/Manager/chipManager.cpp
    src/Manager/timerManager.cpp
    src/hardware/hardware.cpp
    src/timer/timer.cpp
)

set(HEADERS
    include/app/app.h
    include/app/config.h
    include/cmdParser/cmdParser.h
    include/chip/chip.h
    include/Logger/logger.h
    include/Manager/chipManager.h
    include/Manager/timerManager.h
    include/hardware/hardware.h
    include/timer/timer.h
)

# Define executable
add_executable(HardwareManager ${SOURCES} ${HEADERS})

# Link pthread for timers
find_package(Threads REQUIRED)
target_link_libraries(HardwareManager PRIVATE Threads::Threads)

# Compiler warnings
if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(HardwareManager PRIVATE -Wall -Wextra -Wpedantic)
elseif (CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
    target_compile_options(HardwareManager PRIVATE /W4 /permissive-)
endif()
