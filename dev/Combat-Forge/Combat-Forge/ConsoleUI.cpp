#include "ConsoleUI.h"
#include <iostream>

void ConsoleUI::DisplayMainMenu() const
{
    std::cout << "==================================" << std::endl;
    std::cout << "           COMBAT FORGE" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << std::endl;

    std::cout << "1. Create Character" << std::endl;
    std::cout << "2. View All Characters" << std::endl;
    std::cout << "3. Select Character" << std::endl;
    std::cout << "4. Run System Tests" << std::endl;
    std::cout << "0. Exit" << std::endl;

    std::cout << std::endl;
    std::cout << "==================================" << std::endl;
}

void ConsoleUI::DisplayCharacterMenu() const
{
    std::cout << "================================" << std::endl;
    std::cout << "      CHARACTER MANAGEMENT" << std::endl;
    std::cout << "================================" << std::endl;
    std::cout << std::endl;

    std::cout << "1. View Character Stats" << std::endl;
    std::cout << "0. Return to Main Menu" << std::endl;

    std::cout << std::endl;
    std::cout << "================================" << std::endl;
}