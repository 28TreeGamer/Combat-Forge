#include "TestingSandbox.h"
#include "Testing.h"
#include <iostream>

// Default Constructor
TestingSandbox::TestingSandbox() :
    consoleUI_(),
    characters_(),
    isRunning_(true)
{}

// Program Flow
void TestingSandbox::Run()
{
    while (isRunning_)
    {
        consoleUI_.DisplayMainMenu();

        int selection = 0;

        std::cout << "Enter Selection: ";

        if (!(std::cin >> selection))
        {
            std::cout << "Invalid input. Exiting program." << std::endl;
            return;
        }

        std::cout << std::endl;

        switch (selection)
        {
        case 1:
            std::cout << "Create Character - Coming Soon" << std::endl;
            break;

        case 2:
            std::cout << "View All Characters - Coming Soon" << std::endl;
            break;

        case 3:
            std::cout << "Select Character - Coming Soon" << std::endl;
            break;

        case 4:
            RunAllTests();
            break;

        case 0:
            isRunning_ = false;
            std::cout << "Exiting Combat Forge." << std::endl;
            break;

        default:
            std::cout << "Invalid Selection." << std::endl;
            break;
        }

        std::cout << std::endl;
    }
}