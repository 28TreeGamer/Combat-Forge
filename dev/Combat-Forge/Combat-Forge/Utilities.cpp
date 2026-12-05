#include "Utilities.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <cstdlib>

// Input Validation
int Utilities::GetIntegerInput(const std::string& prompt)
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
            std::cout << "Invalid input. Please enter a whole number."
                << std::endl;
        }
        catch (const std::out_of_range&)
        {
            std::cout << "Number is out of range. Please try again."
                << std::endl;
        }
    }
}

int Utilities::GetIntegerInRange(
    const std::string& prompt, int min, int max)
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

        std::cout << "Please enter a number between "
            << min << " and " << max << "." << std::endl;
    }
}

float Utilities::GetFloatInput(const std::string& prompt)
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
            std::cout << "Invalid input. Please enter a valid number."
                << std::endl;
        }
        catch (const std::out_of_range&)
        {
            std::cout << "Number is out of range. Please try again."
                << std::endl;
        }
    }
}

float Utilities::GetFloatInRange(
    const std::string& prompt, float min, float max)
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

        std::cout << "Please enter a number between "
            << min << " and " << max << "." << std::endl;
    }
}

std::string Utilities::GetStringInput(const std::string& prompt)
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

        std::cout << "Input cannot be empty. Please try again."
            << std::endl;
    }
}

bool Utilities::GetConfirmation(const std::string& prompt)
{
    while (true)
    {
        std::string input = GetStringInput(prompt + " (Y/N): ");

        if (input == "Y" || input == "y")
        {
            return true;
        }

        if (input == "N" || input == "n")
        {
            return false;
        }

        std::cout << "Invalid input. Please enter Y or N."
            << std::endl;
    }
}

// Console Utilities
void Utilities::ClearConsole()
{
    std::system("cls");
}

void Utilities::PauseConsole()
{
    std::string input;

    std::cout << std::endl;
    std::cout << "Press Enter to continue...";

    if (!std::getline(std::cin, input))
    {
        throw std::runtime_error("Input stream closed.");
    }
}