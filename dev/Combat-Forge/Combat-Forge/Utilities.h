#pragma once

#include <iostream>
#include <stdexcept>
#include <sstream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include "ConsoleColor.h"

// Provides reusable input validation and console functions.
// Uses exception handling to validate user input and prevent invalid selections.
// Provides functions to clear, pause, and format the console.

class Utilities
{
public:
    //============================================================================================================================================================
    //============================== INPUT VALIDATION ============================================================================================================
    //============================================================================================================================================================

    // Retrieves and validates integer input.
    static int GetIntegerInput(const std::string& prompt)
    {
        while (true)
        {
            std::string input;
            std::cout << prompt;

            if (!std::getline(std::cin, input))
            {
                throw std::runtime_error("Input stream closed.");
            }

            try
            {
                std::size_t position = 0;
                int value = std::stoi(input, &position);

                if (position != input.length())
                {
                    throw std::invalid_argument("Invalid characters.");
                }

                return value;
            }
            catch (const std::invalid_argument&)
            {
                ConsoleColor::Print("Invalid input. Please enter a whole number.\n", ConsoleColor::Color::Red);
            }
            catch (const std::out_of_range&)
            {
                ConsoleColor::Print("Number is out of range. Please try again.\n", ConsoleColor::Color::Yellow);
            }
        }
    }

    // Retrieves an integer within the specified range.
    static int GetIntegerInRange(const std::string& prompt, int min, int max)
    {
        if (min > max)
        {
            throw std::invalid_argument("Invalid range.");
        }

        while (true)
        {
            int value = GetIntegerInput(prompt);

            if (value >= min && value <= max)
            {
                return value;
            }

            std::ostringstream message;
            message << "Please enter a number between " << min << " and " << max << ".\n";

            ConsoleColor::Print(message.str(), ConsoleColor::Color::Yellow);
        }
    }

    // Retrieves and validates floating-point input.
    static float GetFloatInput(const std::string& prompt)
    {
        while (true)
        {
            std::string input;
            std::cout << prompt;

            if (!std::getline(std::cin, input))
            {
                throw std::runtime_error("Input stream closed.");
            }

            try
            {
                std::size_t position = 0;
                float value = std::stof(input, &position);

                if (position != input.length() || !std::isfinite(value))
                {
                    throw std::invalid_argument("Invalid number.");
                }

                return value;
            }
            catch (const std::invalid_argument&)
            {
                ConsoleColor::Print("Invalid input. Please enter a valid number.\n", ConsoleColor::Color::Red);
            }
            catch (const std::out_of_range&)
            {
                ConsoleColor::Print("Number is out of range. Please try again.\n", ConsoleColor::Color::Yellow);
            }
        }
    }

    // Retrieves a floating-point number within the specified range.
    static float GetFloatInRange(const std::string& prompt, float min, float max)
    {
        if (!std::isfinite(min) || !std::isfinite(max) || min > max)
        {
            throw std::invalid_argument("Invalid range.");
        }

        while (true)
        {
            float value = GetFloatInput(prompt);

            if (value >= min && value <= max)
            {
                return value;
            }

            std::ostringstream message;
            message << "Please enter a number between " << min << " and " << max << ".\n";

            ConsoleColor::Print(message.str(), ConsoleColor::Color::Yellow);
        }
    }

    // Retrieves and validates nonempty string input.
    static std::string GetStringInput(const std::string& prompt)
    {
        while (true)
        {
            std::string input;
            std::cout << prompt;

            if (!std::getline(std::cin, input))
            {
                throw std::runtime_error("Input stream closed.");
            }

            if (input.find_first_not_of(" \t\r\n") != std::string::npos)
            {
                return input;
            }

            ConsoleColor::Print("Input cannot be empty. Please try again.\n", ConsoleColor::Color::Red);
        }
    }

    // Retrieves and validates a yes or no confirmation.
    static bool GetConfirmation(const std::string& prompt)
    {
        while (true)
        {
            std::string input = GetStringInput(prompt + " (Y/N): ");

            if (input == "Y" || input == "y" || input == "Yes" || input == "yes" || input == "YES")
            {
                return true;
            }

            if (input == "N" || input == "n" || input == "No" || input == "no" || input == "NO")
            {
                return false;
            }

            ConsoleColor::Print("Invalid input. Please enter Y, Yes, N, or No.\n", ConsoleColor::Color::Red);
        }
    }

    //============================================================================================================================================================
    //============================== CONSOLE UTILITIES ===========================================================================================================
    //============================================================================================================================================================

    // Clears the console display.
    static void ClearConsole()
    {
        std::system("cls");
    }

    // Pauses the application until the user presses Enter.
    static void PauseConsole()
    {
        std::string input;
        ConsoleColor::Print("\nPress Enter to continue...", ConsoleColor::Color::Gray);

        if (!std::getline(std::cin, input))
        {
            throw std::runtime_error("Input stream closed.");
        }
    }

    // Formats a floating-point value to the specified decimal precision.
    static std::string FormatDecimal(float value, int precision = 2)
    {
        std::ostringstream output;
        output << std::fixed << std::setprecision(precision) << value;

        return output.str();
    }
};