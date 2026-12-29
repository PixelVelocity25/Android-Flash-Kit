#include "flasher.h"
#include "utils.h"

#include <iostream>
#include <string>

namespace {
std::string askForFile(const std::string& extension) {
    const std::string filename = readLine("Enter exact filename in the current folder: ");
    if (!validLocalFilename(filename, extension)) {
        std::cout << "Use a simple filename ending in " << extension
                  << " (letters, digits, spaces, dots, underscores or hyphens).\n";
        pauseScreen();
        return {};
    }
    if (!fileExists(filename)) {
        std::cout << "Cannot open the file in the current folder.\n";
        pauseScreen();
        return {};
    }
    return filename;
}

std::string localArgument(const std::string& filename) {
    // The directory prefix prevents a filename starting with '-' being
    // interpreted as an option. The filename has already been validated.
#ifdef _WIN32
    return "\".\\" + filename + "\"";
#else
    return "\"./" + filename + "\"";
#endif
}

void executeConfirmed(const std::string& command) {
    // Show the exact command before asking for consent.
    std::cout << "About to run: " << command << '\n';
    if (!confirmAction()) return;
    runCommand(command);
    pauseScreen();
}
}

void flashRecovery() {
    std::cout << "Warning: flashing the wrong partition or image can brick your device.\n";
    const std::string filename = askForFile(".img");
    if (filename.empty()) return;
    std::cout << "1. recovery\n2. boot\n0. Cancel\n";
    const int choice = readMenuChoice("Partition: ", 0, 2);
    if (choice == 0) return;
    const std::string partition = choice == 1 ? "recovery" : "boot";
    std::cout << "Verify device compatibility and the partition layout first.\n";
    executeConfirmed("fastboot flash " + partition + " " + localArgument(filename));
}

void bootTempRecovery() {
    const std::string filename = askForFile(".img");
    if (filename.empty()) return;
    std::cout << "The device must support temporary boot in Fastboot mode.\n";
    executeConfirmed("fastboot boot " + localArgument(filename));
}

void sideloadZip() {
    const std::string filename = askForFile(".zip");
    if (filename.empty()) return;
    std::cout << "Put the device into recovery's ADB sideload mode first.\n";
    executeConfirmed("adb sideload " + localArgument(filename));
}
