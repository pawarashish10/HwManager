Hardware Manager Application

Overview
This project is a Hardware Manager CLI Application designed to simulate hardware management.  
It supports:
- Chip configuration and clearing  
- Apply configuration across all the chips  
- Timer scheduling (up to 3 timers)  
- Hardware operations (ping and LED blink simulation) 

The application runs from the command line and provides an option to redirect hardware [HW] output to a separate terminal. This helps avoid mixing hardware messages with user commands, keeping the main console clear and easy to follow.

##Build Instructions

Requirements
- C++17 or later
- CMake (>= 3.10)
- g++ or clang++ compiler

Steps
Create build directory
>mkdir Build && cd Build

Generate build files
>cmake ..

To Build
>make

The binary will be generated as `./HardwareManager`.

## Run Instructions

Run the application from terminal:
./HardwareManager [--log-level=debug|info|warn|error] [--hw-output=/dev/pts/X]

- `--log-level` → sets the minimum log output level (default = INFO).  
- `--hw-output` → optional, path to another terminal for hardware logs (default = stdout).  
    Note - 
     - Open two terminals terminals/command windows
            - Terminal 1 → run the app normally.  
            - Terminal 2 → Terminal where you want to route your HW output.                   
    - In that terminal 2, run tty.
     > tty
     - This prints the terminal’s device path 
     >/dev/pts/4               (example path here is '/dev/pts/4')
     - Start the application in your terminal 1 with 
     > ./HardwareManager --hw-output=/dev/pts/4.
     - From now on, all [HW] messages (pings, LED blinks) will appear in the second terminal, while your main terminal remains dedicated to commands.

## Commands

Chip Management
- `chip set <id> [-desc=...] [-mem=...] [-ver=...]`  
  Configure a chip (id = 1..3). Example:  
  `chip set 1 -desc=Main -mem=128 -ver=1.0`  
  Note: You can update one or more fields. Fields already set cannot be overwritten.

- `chip show <id>`  
  Show details of a specific chip.

- `chip showAll`  
  Show details of all chips.

- `chip clear <id>`  
  Clear the configuration of the given chip ID (id = 1..3).  

- `chip clearAll`  
  Clear configuration of all chips.

Apply
- `apply`  
  Apply configuration to all chips.  
  Note:This succeeds only if all 3 chips are fully configured.  
  Once applied, hardware status changes to operational (green LED on timers).

Timer Management
- `timer add <sec>`  
  Add a new timer that triggers every `<sec>` seconds. Maximum = 3 timers.  

- `timer set <id> <sec>`  
  Change the interval of an existing timer (id = 1..3).  

- `timer reset <id>`  
  Restart a timer (id = 1..3) with its existing interval.  

- `timer clear <id>`  
  Stop and remove a specific timer.  

- `timer clearAll`  
  Stop and remove all timers.  

- `timer list`  
  Show all timers, whether active or not.

Help
- `help`  
  Show available commands with usage information.

## Logging
Four log levels are supported:
- DEBUG → verbose details
- INFO → general info
- WARN → warnings
- ERROR → only errors

## Example Session
```
$ ./HardwareManager --log-level=info

[INFO] Starting the App

> chip set 1 -desc=Primary -mem=64 -ver=1.0
OK

> chip show 1
Chip ID: 1
Description: Primary
Memory: 64
Version: 1.0
Configured: Yes

> timer add 5
OK

> timer list
Timer 1 -> interval: 5 sec
Timer 2 -> not active
Timer 3 -> not active

> apply
Configuration applied successfully!

> help
Available commands:
  chip set <id> [-desc=...] [-mem=...] [-ver=...]
  chip show <id>
  chip showAll
  chip clear <id>
  chip clearAll
  apply
  timer add <sec>
  timer set <id> <sec>
  timer reset <id>
  timer clear <id>
  timer clearAll
  timer list
  help


## Notes
- Supports up to 3 chips and 3 timers (configurable in code via `MAX_TIMERS`).  
- Thread-safe with mutexes and condition variables.  
- Designed to run on Linux/macOS, with Xcode or Makefile builds supported.
