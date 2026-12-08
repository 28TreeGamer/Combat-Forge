#include <iostream>
#include <exception>
#include "ConsoleUI.h"
#include "CharacterEditor.h"
#include "CharacterManager.h"
#include "CombatManager.h"
#include "Utilities.h"
#include "Testing.h"

// Serves as the entry point for the Combat Forge application.
// The main function is responsible for controlling the application, managing the main menu, and determining when the application starts and exits.
// The function creates and maintains instances of ConsoleUI Class, CharacterEditor Class, CharacterManager Class, and CombatManager Class.
// Character creation, storage, editing, removal, and combat simulations are handled by these supporting classes rather than directly within main.
// Exception handling is used to catch unexpected errors and safely terminate the application.
// Its main purpose is to connect the different systems within the application and control how the user moves between them.

int main()
{
    try
    {
        // Initialize Supporting Classes
        ConsoleUI consoleUI;
        CharacterEditor characterEditor(consoleUI);
        CharacterManager characterManager(consoleUI, characterEditor);
        CombatManager combatManager(consoleUI, characterManager);

        // Initialize Application State
        bool isRunning = true;

        while (isRunning)
        {
            // Display Menu UI
            Utilities::ClearConsole();
            consoleUI.DisplayMainMenu();

            // Get User Selection
            int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 6);

            // Process Menu Selection
            switch (selection)
            {
            case 1:
                characterManager.CreateCharacter();
                break;
            case 2:
                Utilities::ClearConsole();
                characterManager.ViewAllCharacters();
                Utilities::PauseConsole();
                break;
            case 3:
                characterManager.SelectCharacter();
                break;
            case 4:
                characterManager.RemoveCharacter();
                break;
            case 5:
                combatManager.CombatSimulationMenu();
                break;
            case 6:
                Utilities::ClearConsole();
                RunAllTests();
                Utilities::PauseConsole();
                break;
            case 0:
                isRunning = false;
                Utilities::ClearConsole();
                std::cout << "Exiting Combat Forge...\n";
                break;
            }
        }
    }
    catch (const std::exception& exception)
    {
        std::cout << "Application Error: " << exception.what() << "\n";
        return 1;
    }

    return 0;
}