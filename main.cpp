#include "device.h"
#include "flasher.h"
#include "utils.h"

#include <iostream>

namespace {
void diagnostics() {
    // Only fixed commands can reach the shell.
    const char* commands[] = {
        "", "adb version", "fastboot --version", "adb devices -l",
        "adb shell getprop ro.product.model", "adb shell getprop ro.build.version.release",
        "adb shell dumpsys battery", "fastboot getvar product",
        "fastboot getvar current-slot", "adb reboot sideload"
    };
    for (;;) {
        clearScreen();
        std::cout << "Android-Flash-Kit  /  Diagnostics"
                  << (dryRunMode ? "  [DRY RUN]\n" : "  [LIVE]\n")
                  << "--------------------------------------------------\n"
                     "  Platform-Tools\n"
                     "    [1] ADB version      [2] Fastboot version\n\n"
                     "  ADB\n"
                     "    [3] Device details   [4] Phone model\n"
                     "    [5] Android version  [6] Battery status\n\n"
                     "  Fastboot\n"
                     "    [7] Product          [8] Active slot\n\n"
                     "    [9] Reboot to ADB sideload\n"
                     "    [0] Back\n\n";
        const int choice = readMenuChoice("Select: ", 0, 9);
        if (!choice) return;
        if (choice == 9) {
            std::cout << "Command: " << commands[choice] << '\n';
            if (!confirmAction()) continue;
        }
        runCommand(commands[choice]);
        pauseScreen();
    }
}
}

int main() {
    for (;;) {
        clearScreen();
        std::cout << "==================================================\n"
                  << "  Android-Flash-Kit     " << (dryRunMode ? "[ DRY RUN ]" : "[ LIVE - DEVICE COMMANDS ON ]") << '\n'
                  << "==================================================\n"
                     "  Device\n"
                     "    [1] Check Platform-Tools    [2] List devices\n"
                     "    [6] Reboot                  [9] Diagnostics\n\n"
                     "  Recovery and ROMs\n"
                     "    [3] Flash recovery or boot image     .img\n"
                     "    [4] Boot temporary recovery          .img\n"
                     "    [5] Sideload ZIP via ADB             .zip\n\n"
                     "  Setup\n"
                     "    [7] Toggle dry run\n"
                     "    [8] Download Platform-Tools for Windows\n"
                     "--------------------------------------------------\n"
                     "    [0] Exit\n\n";
        switch (readMenuChoice("Select: ", 0, 9)) {
        case 0: return 0;
        case 1: checkTools(); break;
        case 2: checkDevice(); break;
        case 3: flashRecovery(); break;
        case 4: bootTempRecovery(); break;
        case 5: sideloadZip(); break;
        case 6: rebootMenu(); break;
        case 9: diagnostics(); break;
        case 8: downloadTools(); break;
        case 7:
            if (dryRunMode) {
                std::cout << "Live mode can modify your device.\n";
                if (confirmAction()) dryRunMode = false;
            } else {
                dryRunMode = true;
            }
            std::cout << "Dry-run mode: " << (dryRunMode ? "ON" : "OFF") << '\n';
            break;
        }
        pauseScreen();
    }
}
