#pragma once

#include <iostream>
#include <string>

#ifdef _WIN32
#define NOMINMAX
#include <Windows.h>
#endif

// Provides reusable console text colors.
// Uses Windows console functions to change text colors and restore the original color.

namespace ConsoleColor
{
    // Console Colors
    enum class Color
    {
        White,
        Gray,
        Red,
        Green,
        Blue,
        Purple,
        Yellow,
        Cyan
    };

    // Displays a message using the selected console color.
    inline void Print(const std::string& message, Color textColor)
    {
        #ifdef _WIN32

        // Retrieve Original Console Attributes
        HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_SCREEN_BUFFER_INFO original{};

        if (output != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(output, &original))
        {
            // Set Default Console Color
            WORD color = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;

            // Determine Selected Console Color
            switch (textColor)
            {
            case Color::White:
                break;
            case Color::Gray:
                color = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
                break;
            case Color::Red:
                color = FOREGROUND_RED | FOREGROUND_INTENSITY;
                break;
            case Color::Green:
                color = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
                break;
            case Color::Blue:
                color = FOREGROUND_BLUE | FOREGROUND_INTENSITY;
                break;
            case Color::Purple:
                color = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
                break;
            case Color::Yellow:
                color = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
                break;
            case Color::Cyan:
                color = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
                break;
            }

            // Apply Console Color
            std::cout.flush();
            SetConsoleTextAttribute(output, color);

            // Display Message
            std::cout << message;
            std::cout.flush();

            // Restore Original Console Attributes
            SetConsoleTextAttribute(output, original.wAttributes);
            return;
        }
        #endif

        // Display Message Without Color
        std::cout << message;
    }
};