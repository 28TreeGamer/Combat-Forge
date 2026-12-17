#include <iostream>
#include <string>
#include "CharacterManager.h"
#include "CharacterTemplate.h"
#include "CharacterEditor.h"
#include "Character.h"
#include "ConsoleUI.h"
#include "EnumLibrary.h"
#include "Utilities.h"
#include "ConsoleColor.h"

// Manages character creation, storage, selection, and removal.
// Stores characters in a vector to maintain the character list.
// Works with ConsoleUI and CharacterEditor to display and edit characters.
// Uses SaveManager to save character data between sessions.

//============================================================================================================================================================
//================================ CONSTRUCTOR ===============================================================================================================
//============================================================================================================================================================

CharacterManager::CharacterManager(ConsoleUI& consoleUI, CharacterEditor& characterEditor) :
    consoleUI_(consoleUI),
    characterEditor_(characterEditor),
    characters_(),
    saveManager_()
{}

//============================================================================================================================================================
//============================= CHARACTER CREATION ===========================================================================================================
//============================================================================================================================================================

// Creates a character, assigns a class, and adds it to character storage.
void CharacterManager::CreateCharacter()
{
    // Display UI
    Utilities::ClearConsole();
    ConsoleColor::Print("==================================\n",     ConsoleColor::Color::Gray);
    ConsoleColor::Print("        CREATE CHARACTER\n",               ConsoleColor::Color::Cyan);
    ConsoleColor::Print("==================================\n\n",   ConsoleColor::Color::Gray);

    // Get Character Name
    std::string name = Utilities::GetStringInput("Enter Character Name (0 to Cancel): ");

    // Cancel Character Creation
    if (name == "0")
    {
        ConsoleColor::Print("\nCharacter creation cancelled.\n", ConsoleColor::Color::Gray);
        Utilities::PauseConsole();
        return;
    }

    // Create Character
    Character character(name);

    // Select Character Class
    if (!SelectCharacterClass(character))
    {
        ConsoleColor::Print("\nCharacter creation cancelled.\n", ConsoleColor::Color::Gray);
        Utilities::PauseConsole();
        return;
    }

    // Store Character
    characters_.push_back(character);

    // Save Characters
    if (!SaveCharacters())
    {
        characters_.pop_back();
        Utilities::PauseConsole();
        return;
    }

    // Retrieve Stored Character
    Character& storedCharacter = characters_.back();

    // Display Result
    if (storedCharacter.GetCharacterClass() == CharacterClass::None)
    {
        ConsoleColor::Print("\n" + storedCharacter.GetName() + " has been successfully created with no assigned class.\n", ConsoleColor::Color::Green);
    }
    else
    {
        ConsoleColor::Print("\n" + storedCharacter.GetName() + " has been successfully created as a " + storedCharacter.GetCharacterClassName() + " Class.\n", ConsoleColor::Color::Green);
    }

    Utilities::PauseConsole();

    // Customize Character
    if (storedCharacter.GetCharacterClass() == CharacterClass::Custom)
    {
        characterEditor_.EditCharacter(storedCharacter, characters_);
    }
}

// Assigns a character class and returns whether class selection was completed.
bool CharacterManager::SelectCharacterClass(Character& character)
{
    // Display Menu UI
    std::cout << "\n";
    consoleUI_.DisplayCharacterClassMenu();

    // Get User Selection
    int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 5);

    // Process Menu Selection
    switch (selection)
    {
    case 1:
        CharacterTemplate::ApplyTemplate(character, CharacterClass::Custom);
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
    case 5:
        CharacterTemplate::ApplyTemplate(character, CharacterClass::None);
        break;
    case 0:
        return false;
    }

    return true;
}

//============================================================================================================================================================
//============================ CHARACTER MANAGEMENT ==========================================================================================================
//============================================================================================================================================================

// Displays all characters stored in CharacterManager.
void CharacterManager::ViewAllCharacters() const
{
    consoleUI_.DisplayCharacterList(characters_);
}

// Allows the user to browse stored character stats or delete all characters.
void CharacterManager::BrowseCharacters()
{
    bool isBrowsingCharacters = true;

    while (isBrowsingCharacters)
    {
        // Display Character List
        Utilities::ClearConsole();
        ViewAllCharacters();

        // Determine Delete All Selection
        int deleteAllSelection = static_cast<int>(characters_.size()) + 1;

        // Display Menu Options
        std::cout << "\nSelect a character to view their stats.\n\n";
        ConsoleColor::Print(std::to_string(deleteAllSelection) + ". Delete All Characters\n", ConsoleColor::Color::Red);
        ConsoleColor::Print("0. Return to Main Menu\n\n", ConsoleColor::Color::Gray);

        // Get User Selection
        int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, deleteAllSelection);

        // Return to Main Menu
        if (selection == 0)
        {
            isBrowsingCharacters = false;
            continue;
        }

        // Delete All Characters
        if (selection == deleteAllSelection)
        {
            DeleteAllCharacters();
            continue;
        }

        // Retrieve Selected Character
        const Character* character = GetCharacter(selection - 1);

        if (character == nullptr)
        {
            ConsoleColor::Print("Invalid character selection.\n", ConsoleColor::Color::Red);
            Utilities::PauseConsole();
            continue;
        }

        // Display Character Stats
        Utilities::ClearConsole();
        consoleUI_.DisplayCharacterStats(*character);
        Utilities::PauseConsole();
    }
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
        // Preserve Character
        Character removedCharacter = characters_[selection - 1];

        // Remove Character
        characters_.erase(characters_.begin() + (selection - 1));

        // Save Characters
        if (SaveCharacters())
        {
            ConsoleColor::Print(name + " has been successfully removed.\n", ConsoleColor::Color::Green);
        }
        else
        {
            // Restore Character
            characters_.insert(characters_.begin() + (selection - 1), removedCharacter);
        }
    }
    else
    {
        ConsoleColor::Print("Character removal cancelled.\n", ConsoleColor::Color::Gray);
    }

    Utilities::PauseConsole();
}

// Removes all stored characters and deletes the save file.
void CharacterManager::DeleteAllCharacters()
{
    // Prepare UI
    Utilities::ClearConsole();

    // Display Warning
    ConsoleColor::Print("WARNING: This will permanently delete all characters and saved character data.\n\n", ConsoleColor::Color::Red);

    // Confirm Character Deletion
    if (!Utilities::GetConfirmation("Are you sure you want to delete all characters?"))
    {
        ConsoleColor::Print("\nCharacter deletion cancelled.\n", ConsoleColor::Color::Gray);
        Utilities::PauseConsole();
        return;
    }

    // Delete Save File
    if (!saveManager_.DeleteSaveFile())
    {
        ConsoleColor::Print("\nUnable to delete the save file.\n", ConsoleColor::Color::Red);
        Utilities::PauseConsole();
        return;
    }

    // Remove All Characters
    characters_.clear();

    ConsoleColor::Print("\nAll characters and saved character data have been successfully deleted.\n", ConsoleColor::Color::Green);

    Utilities::PauseConsole();
}

//============================================================================================================================================================
//============================== CHARACTER MENU ==============================================================================================================
//============================================================================================================================================================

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
        std::cout << "Class: " << character.GetCharacterClassName() << "\n";
        std::cout << "Level: " << character.GetLevel() << "\n\n";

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
            characterEditor_.EditCharacter(character, characters_);
            break;

        case 3:
            characterEditor_.ManageResources(character, characters_);
            break;

        case 0:
            isManagingCharacter = false;
            break;
        }
    }
}

//============================================================================================================================================================
//============================ CHARACTER RETRIEVAL ===========================================================================================================
//============================================================================================================================================================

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

//============================================================================================================================================================
//=============================== SAVE MANAGEMENT ============================================================================================================
//============================================================================================================================================================

// Saves the current character list.
bool CharacterManager::SaveCharacters() const
{
    if (!saveManager_.SaveCharacters(characters_))
    {
        ConsoleColor::Print("\nUnable to save character data.\n", ConsoleColor::Color::Red);
        return false;
    }

    return true;
}

// Loads the saved character list.
bool CharacterManager::LoadCharacters()
{
    if (!saveManager_.LoadCharacters(characters_))
    {
        ConsoleColor::Print("\nUnable to load character data.\n", ConsoleColor::Color::Red);
        return false;
    }

    return true;
}