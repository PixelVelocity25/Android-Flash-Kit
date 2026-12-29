# Android-Flash-Kit

A Windows console wizard for checking Android devices, booting recovery images,
flashing recovery or boot partitions, and sideloading ZIP packages with ADB
and Fastboot.

## Download for Windows x64

**[Download Android-Flash-Kit 1.0 (.exe)](https://github.com/PixelVelocity25/Android-Flash-Kit/releases/download/v1.0/Android-Flash-Kit-1.0.exe)** · [Release notes](https://github.com/PixelVelocity25/Android-Flash-Kit/releases/tag/v1.0)

Save the executable in a dedicated folder you control. The prebuilt wizard
runs without a compiler. To verify the download, open PowerShell in that
folder and compare the output of the following command with the SHA-256 below.

```powershell
(Get-FileHash .\Android-Flash-Kit-1.0.exe -Algorithm SHA256).Hash
```

```text
278a2c0fa727883299bab9624cfe7551e7f89037c28585788dfb22a79979e4ae
```

## First run

1. Double-click `Android-Flash-Kit-1.0.exe` or run `.\Android-Flash-Kit-1.0.exe`
   from PowerShell in its folder. Press a number to select a menu item.
2. Press **1** to check for ADB and Fastboot. If missing, press **8** and
   type `YES` to download Google's Platform-Tools into the current folder.
   This installs tools on your PC even in dry-run mode.
3. Connect one device by USB. For normal ADB use, enable USB debugging,
   unlock the phone and accept the authorization prompt.
4. The wizard starts in **DRY RUN**. Press **2** to preview the device
   commands. To see connected devices, press **7**, type `YES` and press
   Enter, then press **2** again. Check the serial number and device state.
5. Press **7** again to return to dry run before previewing a flash.
   Press **0** to go back from a submenu or exit from the main menu.

## Using the wizard

Place your file in the current working folder. Enter just its filename,
such as `recovery.img` or `update.zip`, without quotes or a directory path.

| Key | Action | Device mode |
| --- | --- | --- |
| 3 | Flash an image to recovery or boot | Fastboot |
| 4 | Boot a temporary recovery image | Fastboot with temporary boot support |
| 5 | Sideload a ZIP package | Recovery with ADB sideload enabled |
| 6 | Reboot the device | ADB or Fastboot, as shown in the submenu |
| 9 | Check tool versions, device details, battery or active slot, or reboot to sideload | Depends on the selected command |

Review the command and partition in dry run. When ready, switch to **LIVE**
with **7**, select the action again and check the command before confirming.
Type `YES` in any letter case and press Enter to confirm. Any other response
cancels the action. Read the result before returning to the menu.

## Safety

**Warning:** Flashing or sideloading incompatible files can erase data or
render a device unusable. Back up your data, verify the device model, image
compatibility, partition layout and bootloader state, and follow the device
manufacturer's instructions. Many A/B devices lack a recovery partition.
Flashing a boot image can prevent the device from starting. Users are
responsible for their devices and any changes they make.

## Build from source on Windows

With MinGW-w64 g++ on PATH, run these commands from the project directory.

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp utils.cpp device.cpp flasher.cpp -o Android-Flash-Kit.exe
.\Android-Flash-Kit.exe
```

## Releases

Push a version tag such as `v1.1` or `v1.2.0` to build the Windows x64
executable with g++ and run a dry-run smoke test. GitHub Actions creates
the corresponding release if needed and uploads the executable. Rerunning
the workflow replaces the same asset on that release.

[Browse all releases](https://github.com/PixelVelocity25/Android-Flash-Kit/releases)

## macOS and Linux

Support for macOS and Linux is **in development**. Prebuilt releases currently
target Windows x64.
