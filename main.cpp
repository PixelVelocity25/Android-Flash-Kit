#include "device.h"
#include "flasher.h"
#include "utils.h"

#include <iostream>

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
                  << "0. Exit\n";
        switch (readMenuChoice("Select: ", 0, 8)) {
        case 0: return 0;
        case 1: checkTools(); break;
        case 2: checkDevice(); break;
        case 3: flashRecovery(); break;
        case 4: bootTempRecovery(); break;
        case 5: sideloadZip(); break;
        case 6: rebootMenu(); break;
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
