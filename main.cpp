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
        std::cout << "1. ADB version\n2. Fastboot version\n3. Detailed ADB devices\n"
                     "4. Phone model\n5. Android version\n6. Battery status\n"
                     "7. Fastboot product\n8. Fastboot active slot\n"
                     "9. Reboot to ADB sideload\n0. Back\n";
        const int choice = readMenuChoice("Select: ", 0, 9);
        if (!choice) return;
        if (choice == 9) {
            std::cout << "Command: " << commands[choice] << '\n';
            if (!confirmAction()) continue;
        }
        runCommand(commands[choice]);
        pauseScreen();
        clearScreen();
    }
}
}

int main() {
    for (;;) {
        clearScreen();
        std::cout << "=== Android-Flash-Kit ===\n"
                  << "Dry-run mode: " << (dryRunMode ? "ON" : "OFF") << "\n\n"
                  << "1. Check Environment (ADB & Fastboot installed?)\n"
                  << "2. Check Connected Device\n"
                  << "3. Flash Custom Recovery (.img)\n"
                  << "4. Boot Temporary Recovery (.img)\n"
                  << "5. ADB Sideload ROM / Magisk (.zip)\n"
                  << "6. Reboot Menu\n"
                  << "7. Toggle Dry-Run Mode\n"
                  << "8. Download Android Platform-Tools (Windows)\n"
                  << "9. Diagnostics and sideload reboot\n"
                  << "0. Exit\n";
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
