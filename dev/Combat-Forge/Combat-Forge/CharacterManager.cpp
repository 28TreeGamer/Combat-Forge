#include <iostream>
#include <string>
#include "CharacterManager.h"
#include "CharacterTemplate.h"
#include "Utilities.h"
#include "ConsoleColor.h"

// Manages character creation, storage, selection, and removal.
// Stores characters in a vector to maintain the character list.
// Works with ConsoleUI and CharacterEditor to display and edit characters.

//==============================================================================
//================================ CONSTRUCTOR =================================
//==============================================================================

CharacterManager::CharacterManager(ConsoleUI& consoleUI, CharacterEditor& characterEditor) :
    consoleUI_(consoleUI),
    characterEditor_(characterEditor),
    characters_()
{}

//==============================================================================
//============================= CHARACTER CREATION =============================
//==============================================================================

// Creates a character, assigns a class, and adds it to character storage.
void CharacterManager::CreateCharacter()
{
    // Display UI
    Utilities::ClearConsole();
    ConsoleColor::Print("===== CREATE CHARACTER =====\n\n", ConsoleColor::Color::Cyan);

    // Get Character Name
    std::string name = Utilities::GetStringInput("Enter Character Name: ");

    // Create Character
    Character character(name);
    SelectCharacterClass(character);

    // Store Character
    characters_.push_back(character);

    // Display Result
    Utilities::ClearConsole();

    if (character.GetCharacterClass() == CharacterClass::None)
    {
        ConsoleColor::Print(character.GetName() + " has been successfully created with no assigned class.\n", ConsoleColor::Color::Green);
    }
    else
    {
        ConsoleColor::Print(character.GetName() + " has been successfully created as a " + character.GetCharacterClassName() + " Class.\n", ConsoleColor::Color::Green);
    }

    Utilities::PauseConsole();
}

// Assigns a character class and allows customization when selected.
void CharacterManager::SelectCharacterClass(Character& character)
{
    // Display Menu UI
    Utilities::ClearConsole();
    consoleUI_.DisplayCharacterClassMenu();
    std::cout << "Character: " << character.GetName() << "\n\n";

    // Get User Selection
    int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 4);

    // Process Menu Selection
    switch (selection)
    {
    case 1:
        CharacterTemplate::ApplyTemplate(character, CharacterClass::Custom);
        characterEditor_.EditCharacter(character);
        break;
    case 2:
        CharacterTemplate::ApplyTemplate(character, CharacterClass::Warrior);
        break;
    case 3:
        CharacterTemplate::ApplyTemplate(character, CharacterClass::Mage);
        break;
    case 4:
        CharacterTemplate::ApplyTemplate(character, CharacterClass::Ranger);
        break;
    case 0:
        CharacterTemplate::ApplyTemplate(character, CharacterClass::None);
        break;
    }
}

//==============================================================================
//============================ CHARACTER MANAGEMENT ============================
//==============================================================================

// Displays all characters stored in CharacterManager.
void CharacterManager::ViewAllCharacters() const
{
    consoleUI_.DisplayCharacterList(characters_);
}

// Allows the user to select a stored character for management.
void CharacterManager::SelectCharacter()
{
    // Prepare UI
    Utilities::ClearConsole();

    // Validate Character Availability
    if (characters_.empty())
    {
        ConsoleColor::Print("No characters are available.\n", ConsoleColor::Color::Yellow);
        Utilities::PauseConsole();
        return;
    }

    // Display Character List
    ViewAllCharacters();
    std::cout << "\n";

    // Get User Selection
    int selection = Utilities::GetIntegerInRange("Select Character (0 to Return): ", 0, static_cast<int>(characters_.size()));

    // Return to Previous Menu
    if (selection == 0)
    {
        return;
    }

    // Retrieve Selected Character
    Character* character = GetCharacter(selection - 1);

    // Validate Character Pointer
    if (character == nullptr)
    {
        ConsoleColor::Print("Invalid character selection.\n", ConsoleColor::Color::Red);
        Utilities::PauseConsole();
        return;
    }

    // Open Character Menu
    CharacterMenu(*character);
}

// Removes a selected character after receiving user confirmation.
void CharacterManager::RemoveCharacter()
{
    // Prepare UI
    Utilities::ClearConsole();

    // Validate Character Availability
    if (characters_.empty())
    {
        ConsoleColor::Print("No characters are available to remove.\n", ConsoleColor::Color::Yellow);
        Utilities::PauseConsole();
        return;
    }

    // Display Character List
    ViewAllCharacters();
    std::cout << "\n";

    // Get User Selection
    int selection = Utilities::GetIntegerInRange("Select Character to Remove (0 to Return): ", 0, static_cast<int>(characters_.size()));

    // Return to Previous Menu
    if (selection == 0)
    {
        return;
    }

    // Retrieve Character Name
    std::string name = characters_[selection - 1].GetName();

    // Confirm Character Removal
    bool confirmed = Utilities::GetConfirmation("Are you sure you want to remove " + name + "?");

    // Process Character Removal
    if (confirmed)
    {
        characters_.erase(characters_.begin() + (selection - 1));
        ConsoleColor::Print(name + " has been successfully removed.\n", ConsoleColor::Color::Green);
    }
    else
    {
        ConsoleColor::Print("Character removal cancelled.\n", ConsoleColor::Color::Gray);
    }

    Utilities::PauseConsole();
}

//==============================================================================
//============================== CHARACTER MENU ================================
//==============================================================================

// Displays the selected character menu and handles user selections.
void CharacterManager::CharacterMenu(Character& character)
{
    // Initialize Menu State
    bool isManagingCharacter = true;

    while (isManagingCharacter)
    {
        // Display Menu UI
        Utilities::ClearConsole();
        consoleUI_.DisplayCharacterMenu();
        std::cout << "Selected Character: " << character.GetName() << "\n";
        std::cout << "Class: " << character.GetCharacterClassName() << "\n\n";

        // Get User Selection
        int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 3);

        // Process Menu Selection
        switch (selection)
        {
        case 1:
            Utilities::ClearConsole();
            consoleUI_.DisplayCharacterStats(character);
            Utilities::PauseConsole();
            break;
        case 2:
            characterEditor_.EditCharacter(character);
            break;
        case 3:
            characterEditor_.ManageResources(character);
            break;
        case 0:
            isManagingCharacter = false;
            break;
        }
    }
}

//==============================================================================
//============================ CHARACTER RETRIEVAL =============================
//==============================================================================

// Returns a pointer to the selected character if the index is valid.
Character* CharacterManager::GetCharacter(int index)
{
    // Validate Character Index
    if (index < 0 || index >= static_cast<int>(characters_.size()))
    {
        return nullptr;
    }
    // Retrieve Character Address
    return &characters_[index];
}

// Returns a read-only pointer to the selected character if the index is valid.
const Character* CharacterManager::GetCharacter(int index) const
{
    // Validate Character Index
    if (index < 0 || index >= static_cast<int>(characters_.size()))
    {
        return nullptr;
    }
    // Retrieve Character Address
    return &characters_[index];
}