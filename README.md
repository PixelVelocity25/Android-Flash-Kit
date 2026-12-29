# Android-Flash-Kit

A Windows console wizard for checking Android devices, booting recovery images,
flashing recovery or boot partitions, and sideloading ZIP packages with ADB
and Fastboot.

## Requirements

- Windows and a C++17 compiler such as MinGW-w64 g++
- Android SDK Platform-Tools, with `adb.exe` and `fastboot.exe` on PATH
- A compatible device, USB connection and appropriate drivers

## Build

From the project directory, run

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp utils.cpp device.cpp flasher.cpp -o Android-Flash-Kit.exe
.\Android-Flash-Kit.exe
```

Place image and ZIP files in the current working directory. Enter the exact
filename when prompted. Simple filenames may contain letters, digits, spaces,
dots, underscores and hyphens.

## Usage and safety

Dry-run mode is enabled at startup. It displays commands without executing
ADB or Fastboot. Use menu option 7 to enable live execution. Flashing,
temporary boot and sideload require an exact `YES` confirmation.

**Warning:** Flashing or sideloading incompatible files can erase data or
render a device unusable. Back up your data, verify the device model, image
compatibility, partition layout and bootloader state, and follow the device
manufacturer's instructions. Many A/B devices lack a recovery partition.
Flashing a boot image can prevent the device from starting. Users are
responsible for their devices and any changes they make.

For sideload, enter the recovery's ADB sideload mode first. ADB requires
authorization where applicable. Connect only the intended device.

## macOS and Linux

The source includes platform-specific screen clearing, PATH detection and
local filename handling. Build with a C++17 compiler using the same source
files and omit the `.exe` suffix. Install Platform-Tools and ensure both
commands are on PATH.
