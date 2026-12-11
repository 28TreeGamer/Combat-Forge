#pragma once

#include <string>

// Provides reusable input validation and console functions.
// Uses exception handling to validate user input and prevent invalid selections.
// Provides functions to clear and pause the console.

class Utilities
{
public:
    // Input Validation
    static int GetIntegerInput(const std::string& prompt);
    static float GetFloatInput(const std::string& prompt);
    static std::string GetStringInput(const std::string& prompt);
    static int GetIntegerInRange(const std::string& prompt, int min, int max);
    static float GetFloatInRange(const std::string& prompt, float min, float max);
    static bool GetConfirmation(const std::string& prompt);

    // Console Utilities
    static void ClearConsole();
    static void PauseConsole();
};