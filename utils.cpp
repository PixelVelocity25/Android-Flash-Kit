#include "utils.h"

#include <filesystem>
#include <sstream>
#include <cstdio>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>

#ifdef _WIN32
#include <conio.h>
#include <io.h>
#endif

bool dryRunMode = true;

std::string readLine(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
        // Exit cleanly when input is closed, including redirected input.
        std::exit(0);
    }
    return line;
}

int readMenuChoice(const std::string& prompt, int minimum, int maximum) {
#ifdef _WIN32
    // Read one console key without changing line input for files or confirmations.
    if (_isatty(_fileno(stdin))) {
        std::cout << prompt << std::flush;
        for (;;) {
            const int key = _getch();
            if (key == 0 || key == 224) {
                _getch(); // Consume the scan code of an extended key.
                continue;
            }
            if (key == '\r' || key == '\n') continue;
            if (key >= '0' + minimum && key <= '0' + maximum) {
                std::cout << static_cast<char>(key) << '\n';
                return key - '0';
            }
            std::cout << "\nPlease enter a listed number.\n" << prompt << std::flush;
        }
    }
#endif
    for (;;) {
        const std::string input = readLine(prompt);
        if (input.size() == 1 && input[0] >= '0' && input[0] <= '9') {
            const int choice = input[0] - '0';
            if (choice >= minimum && choice <= maximum) return choice;
        }
        std::cout << "Please enter a listed number.\n";
    }
}

bool fileExists(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    return file.is_open() && file.good();
}

bool validLocalFilename(const std::string& filename, const std::string& extension) {
    // Restrict input to a simple filename. Shell metacharacters, paths and
    // environment expansions must never reach system().
    if (filename.size() <= extension.size()) return false;
    for (unsigned char ch : filename) {
        if (!(std::isalnum(ch) || ch == ' ' || ch == '_' || ch == '-' || ch == '.'))
            return false;
    }
    std::string suffix = filename.substr(filename.size() - extension.size());
    std::transform(suffix.begin(), suffix.end(), suffix.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return suffix == extension;
}

bool confirmAction() {
    std::string answer = readLine("Type YES to continue: ");
    for (char& ch : answer)
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    return answer == "YES";
}

int runCommand(const std::string& command) {
    std::cout << "Command: " << command << '\n';
    if (dryRunMode) {
        std::cout << "[Dry run] Command not executed.\n";
        return 0;
    }
    std::string actual = command;
#ifdef _WIN32
    const auto tool = command.substr(0, command.find(' '));
    std::error_code error;
    if (std::filesystem::is_regular_file("platform-tools/" + tool + ".exe", error))
        actual = ".\\platform-tools\\" + tool + ".exe" + command.substr(tool.size());
#endif
    const bool reboot = command.find("adb reboot") == 0;
    const bool sideload = command.find("adb sideload ") == 0;
    if (reboot || command.find("adb shell ") == 0 || sideload || command == "adb devices") {
        const auto list = actual.substr(0, actual.find(' ')) + " devices";
#ifdef _WIN32
        auto pipe = _popen(list.c_str(), "r");
#else
        auto pipe = popen(list.c_str(), "r");
#endif
        if (!pipe) return 1;
        char line[1024];
        int count = 0;
        std::string state;
        while (std::fgets(line, sizeof line, pipe)) {
            std::cout << line;
            std::istringstream row(line);
            std::string serial, status;
            if (row >> serial >> status && serial != "*" &&
                std::string(line).find("List of devices attached") != 0) {
                ++count;
                state = status;
            }
        }
#ifdef _WIN32
        const int status = _pclose(pipe);
#else
        const int status = pclose(pipe);
#endif
        if (status != 0) {
            std::cout << "ADB device query failed. Check Platform-Tools (options 1 and 8).\n";
            return 1;
        }
        if (count != 1) {
            std::cout << (count ? "Connect only the intended device.\n" :
                "No ADB device. Check USB cable, drivers and debugging or recovery mode.\n");
            return 1;
        }
        if (state == "unauthorized") {
            std::cout << "Unlock the phone and accept Allow USB debugging for this computer.\n"
                         "If the prompt is missing, reconnect USB and toggle USB debugging. Retry option 2.\n";
            return 1;
        }
        if (state == "offline") {
            std::cout << "Device offline. Reconnect USB and retry option 2.\n";
            return 1;
        }
        if (command == "adb devices") return 0;
        if (sideload ? state != "sideload" : (state != "device" && state != "recovery")) {
            std::cout << (sideload ? "Select Apply update from ADB in recovery first.\n" :
                                     "Reboot requires normal ADB or recovery mode.\n");
            return 1;
        }
    }
    const int result = std::system(actual.c_str());
    if (result != 0) std::cout << "Command failed (system status " << result << ").\n";
    return result;
}

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void pauseScreen() {
    readLine("Press Enter to return to the menu...");
}
