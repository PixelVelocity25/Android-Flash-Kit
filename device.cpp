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
    if (exists("platform-tools") || exists(".")) return true;
#endif
    while (std::getline(entries, entry, separator)) {
        if (entry.size() >= 2 && entry.front() == '"' && entry.back() == '"')
            entry = entry.substr(1, entry.size() - 2);
        if (!entry.empty() && exists(entry)) return true;
    }
    return false;
}
}

void downloadTools() {
#ifdef _WIN32
    std::cout << "Download Google's Windows Platform-Tools into .\\platform-tools?\n"
                 "This installs PC tools even in dry-run mode. Existing folders are preserved.\n";
    if (!confirmAction()) return;
    // Stage on the same volume so an interrupted download never exposes partial tools.
    const char* install = R"(powershell.exe -NoProfile -NonInteractive -Command "
        $ErrorActionPreference='Stop';
        if(Test-Path -LiteralPath './platform-tools'){throw 'platform-tools already exists. Move it before reinstalling.'};
        $stage=New-Item -ItemType Directory -Path ([guid]::NewGuid().ToString());
        try {
            $zip=Join-Path $stage.FullName 'tools.zip';
            Invoke-WebRequest -UseBasicParsing -Uri 'https://dl.google.com/android/repository/platform-tools-latest-windows.zip' -OutFile $zip;
            Add-Type -AssemblyName System.IO.Compression.FileSystem; [IO.Compression.ZipFile]::ExtractToDirectory($zip,$stage.FullName);
            $src=Join-Path $stage.FullName 'platform-tools';
            foreach($file in 'adb.exe','fastboot.exe','AdbWinApi.dll','AdbWinUsbApi.dll'){
                if(!(Test-Path -LiteralPath (Join-Path $src $file) -PathType Leaf)){throw 'Incomplete archive'}
            }
            [IO.Directory]::Move($src,(Join-Path (Get-Location).Path 'platform-tools'))
        } finally {Remove-Item -LiteralPath $stage.FullName -Recurse -Force}
    ")";
    std::string script(install);
    // cmd.exe accepts a single line. Preserve PowerShell statement boundaries.
    for (char& ch : script) if (ch == '\n') ch = ' ';
    if (std::system(script.c_str()) == 0) {
        checkTools();
        return;
    }
    std::cout << "Installation failed. Check the message above.\n";
#else
    std::cout << "Install Android Platform-Tools on PATH for this OS.\n";
#endif
    pauseScreen();
}

void checkTools() {
    for (const std::string name : {"adb", "fastboot"}) {
        const bool found = toolOnPath(name);
        std::cout << name << (found ? " found.\n" : " not found. Add platform-tools to PATH.\n");
    }
    pauseScreen();
}

void checkDevice() {
    // The two tools list devices in their respective modes.
    runCommand("adb devices");
    runCommand("fastboot devices");
    pauseScreen();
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
    if (!confirmAction()) return;
    runCommand(commands[choice]);
    pauseScreen();
}
