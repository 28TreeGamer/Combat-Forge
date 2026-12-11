#include <exception>
#include <string>
#include "CharacterEditor.h"
#include "CharacterManager.h"
#include "CombatManager.h"
#include "ConsoleColor.h"
#include "ConsoleUI.h"
#include "MassSimulation.h"
#include "Utilities.h"

// Serves as the entry point for the Combat Forge application.
// The main function is responsible for controlling the application, managing the main menu, and determining when the application starts and exits.
// The function creates and maintains instances of ConsoleUI Class, CharacterEditor Class, CharacterManager Class, CombatManager Class, and MassSimulation Class.
// The function uses Utilities Class to receive and validate user input and ConsoleColor namespace to visually distinguish application messages.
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
        MassSimulation massSimulation;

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
                massSimulation.RunSimulation();
                Utilities::PauseConsole();
                break;
            case 0:
                isRunning = false;
                Utilities::ClearConsole();
                ConsoleColor::Print("Exiting Combat Forge...\n", ConsoleColor::Color::Gray);
                break;
            }
        }
    }
    catch (const std::exception& exception)
    {
        ConsoleColor::Print(std::string("Application Error: ") + exception.what() + "\n", ConsoleColor::Color::Red);
        return 1;
    }

    return 0;
}