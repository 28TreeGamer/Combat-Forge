#include <exception>
#include <string>
#include "CharacterEditor.h"
#include "CharacterManager.h"
#include "CombatManager.h"
#include "ConsoleColor.h"
#include "ConsoleUI.h"
#include "MassSimulation.h"
#include "Utilities.h"

// Initializes the character management, combat management, and mass simulation systems.
// Controls the main menu, program flow, and exception handling.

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

        // Load Saved Characters
        if (!characterManager.LoadCharacters())
        {
            Utilities::PauseConsole();
            return 1;
        }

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
                characterManager.BrowseCharacters();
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