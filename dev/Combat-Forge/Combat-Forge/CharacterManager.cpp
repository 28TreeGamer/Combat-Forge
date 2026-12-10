#include "CharacterManager.h"
#include "CharacterTemplate.h"
#include "Utilities.h"
#include <iostream>

// Defines the functions declared in CharacterManager.h.
// The CharacterManager class is responsible for creating, storing, viewing, selecting, and removing characters.
// All characters(Character.h and Character.cpp) created by the user are stored in a vector owned by this class.
// The class uses CharacterTemplate(CharacterTemplate.h and CharacterTemplate.cpp) to assign character classes and their predefined starting statistics.
// When a character needs to be edited, the class passes that character by reference to CharacterEditor(CharacterEditor.h and CharacterEditor.cpp), which handles the editing process.
// The class uses ConsoleUI(ConsoleUI.h and ConsoleUI.cpp) to display menus and Utilities(Utilities.h and Utilities.cpp) to receive and validate user input.
// The class also provides other classes with access to stored characters when needed, such as when selecting characters to participate in combat.
// Its main purpose is to keep character storage and management in one place without requiring other classes to maintain their own character collections.

//================================ CONSTRUCTOR =================================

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
    std::cout << "===== CREATE CHARACTER =====\n\n";

    // Get Character Name
    std::string name = Utilities::GetStringInput("Enter Character Name: ");

    // Create Character
    Character character(name);
    SelectCharacterClass(character);

    // Store Character
    characters_.push_back(character);

    // Display Result
    Utilities::ClearConsole();
    std::cout << character.GetName() << " has been successfully created";

    if (character.GetCharacterClass() == CharacterClass::None)
    {
        std::cout << " with no assigned class.\n";
    }
    else
    {
        std::cout << " as a " << character.GetClassName() << " Class.\n";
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
        std::cout << "No characters are available.\n";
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
        std::cout << "Invalid character selection.\n";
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
        std::cout << "No characters are available to remove.\n";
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
        std::cout << name << " has been successfully removed.\n";
    }
    else
    {
        std::cout << "Character removal cancelled.\n";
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
        std::cout << "Class: " << character.GetClassName() << "\n\n";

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

