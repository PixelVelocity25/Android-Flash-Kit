#pragma once

#include <string>

extern bool dryRunMode;

bool fileExists(const std::string& filename);
bool confirmAction();
int runCommand(const std::string& command);
void clearScreen();
void pauseScreen();
std::string readLine(const std::string& prompt);
int readMenuChoice(const std::string& prompt, int minimum, int maximum);
bool validLocalFilename(const std::string& filename, const std::string& extension);
