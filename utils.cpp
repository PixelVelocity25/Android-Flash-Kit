#include "utils.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>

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
    return readLine("Type YES to continue: ") == "YES";
}

int runCommand(const std::string& command) {
    std::cout << "Command: " << command << '\n';
    if (dryRunMode) {
        std::cout << "[Dry run] Command not executed.\n";
        return 0;
    }
    const int result = std::system(command.c_str());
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
