#include "device.h"
#include "utils.h"

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <string>

namespace {
// Locate executables without invoking ADB or Fastboot in dry-run mode.
bool toolOnPath(const std::string& name) {
#ifdef _WIN32
    const std::string executable = name + ".exe";
    constexpr char separator = ';';
#else
    const std::string executable = name;
    constexpr char separator = ':';
#endif
    const char* path = std::getenv("PATH");
    std::istringstream entries(path ? path : "");
    std::string entry;
    auto exists = [&](const std::filesystem::path& directory) {
        std::error_code error;
        return std::filesystem::is_regular_file(directory / executable, error);
    };
#ifdef _WIN32
    // Windows command lookup also searches the current directory.
    if (exists(".")) return true;
#endif
    while (std::getline(entries, entry, separator)) {
        if (entry.size() >= 2 && entry.front() == '"' && entry.back() == '"')
            entry = entry.substr(1, entry.size() - 2);
        if (!entry.empty() && exists(entry)) return true;
    }
    return false;
}
}

void checkTools() {
    for (const std::string name : {"adb", "fastboot"}) {
        const bool found = toolOnPath(name);
        std::cout << name << (found ? " found.\n" : " not found. Add platform-tools to PATH.\n");
    }
}

void checkDevice() {
    // The two tools list devices in their respective modes.
    runCommand("adb devices");
    runCommand("fastboot devices");
}

void rebootMenu() {
    std::cout << "1. System (ADB)\n"
                 "2. Recovery (ADB)\n"
                 "3. Bootloader (ADB)\n"
                 "4. System (Fastboot)\n"
                 "0. Back\n";
    const int choice = readMenuChoice("Select: ", 0, 4);
    if (choice == 0) return;
    const char* commands[] = {"", "adb reboot", "adb reboot recovery",
                              "adb reboot bootloader", "fastboot reboot"};
    std::cout << "Ensure the intended device is in the matching mode.\n";
    if (confirmAction()) runCommand(commands[choice]);
    else std::cout << "Cancelled.\n";
}
