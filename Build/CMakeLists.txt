cmake_minimum_required(VERSION 3.14)
project(hw_mgr LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(hw_mgr_lib
    src/log/Logger.cpp
    src/hw/HardwareShim.cpp
    src/core/ChipConfig.cpp
    src/core/ConfigManager.cpp
    src/core/LedPolicy.cpp
    src/timer/Timer.cpp
    src/timer/TimerManager.cpp
    src/cli/CommandParser.cpp
    src/cli/Repl.cpp
    src/app/App.cpp
)

target_include_directories(hw_mgr_lib PUBLIC include)

add_executable(hw_mgr src/main.cpp)
target_link_libraries(hw_mgr PRIVATE hw_mgr_lib)
