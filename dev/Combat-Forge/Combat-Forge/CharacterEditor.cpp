#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "CharacterEditor.h"
#include "Character.h"
#include "CharacterStats.h"
#include "Resource.h"
#include "ConsoleUI.h"
#include "Utilities.h"
#include "ConsoleColor.h"

// Manages changes to existing characters.
// Allows users to edit character names, resources, and attributes.
// Works with ConsoleUI and Utilities to display menus and receive user input.

//============================================================================================================================================================
//================================ CONSTRUCTOR ===============================================================================================================
//============================================================================================================================================================

CharacterEditor::CharacterEditor(ConsoleUI& consoleUI) :
    consoleUI_(consoleUI),
    saveManager_()
{}

//============================================================================================================================================================
//============================= CHARACTER EDITING ============================================================================================================
//============================================================================================================================================================

// Displays the character editing menu and handles user selections.
void CharacterEditor::EditCharacter(Character& character, const std::vector<Character>& characters)
{
    // Initialize Menu State
    bool isEditingCharacter = true;

    while (isEditingCharacter)
    {
        // Display Menu UI
        Utilities::ClearConsole();
        consoleUI_.DisplayCharacterEditMenu();
        std::cout << "Selected Character: " << character.GetName() << "\n\n";

        // Get User Selection
        int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 3);

        // Process Menu Selection
        switch (selection)
        {
        case 1:
            EditCharacterName(character, characters);
            break;

        case 2:
            EditResourceStats(character, characters);
            break;

        case 3:
            EditCharacterAttributes(character, characters);
            break;

        case 0:
            isEditingCharacter = false;
            break;
        }
    }
}

// Updates the selected character's name.
void CharacterEditor::EditCharacterName(Character& character, const std::vector<Character>& characters)
{
    // Display UI
    Utilities::ClearConsole();
    consoleUI_.DisplayCharacterNameEdit(character);

    // Store Previous Character Name
    const std::string previousName = character.GetName();

    // Get User Input
    std::string newName = Utilities::GetStringInput("Enter New Name: ");

    // Update Character Name
    character.SetName(newName);

    // Check for Character Changes
    if (character.GetName() != previousName)
    {
        // Save Characters
        if (saveManager_.SaveCharacters(characters))
        {
            ConsoleColor::Print("\nCharacter name successfully updated to " + character.GetName() + ".\n", ConsoleColor::Color::Green);
        }
        else
        {
            character.SetName(previousName);
            ConsoleColor::Print("\nUnable to save character data.\n", ConsoleColor::Color::Red);
        }
    }
    else
    {
        ConsoleColor::Print("\nCharacter name remains unchanged.\n", ConsoleColor::Color::Gray);
    }

    Utilities::PauseConsole();
}

//============================================================================================================================================================
//=========================== RESOURCE STAT EDITING ==========================================================================================================
//============================================================================================================================================================

// Allows the user to select which resource stats to edit.
void CharacterEditor::EditResourceStats(Character& character, const std::vector<Character>& characters)
{
    // Initialize Menu State
    bool isEditingResources = true;

    // Retrieve Character Stats
    CharacterStats& stats = character.GetStats();

    while (isEditingResources)
    {
        // Display Menu UI
        Utilities::ClearConsole();
        consoleUI_.DisplayResourceStatsEditMenu();
        std::cout << "Selected Character: " << character.GetName() << "\n\n";

        // Get User Selection
        int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 3);

        // Process Menu Selection
        switch (selection)
        {
        case 1:
            EditResourceStat(stats.GetHealth(), "Health", characters);
            break;

        case 2:
            EditResourceStat(stats.GetStamina(), "Stamina", characters);
            break;

        case 3:
            EditResourceStat(stats.GetMana(), "Mana", characters);
            break;

        case 0:
            isEditingResources = false;
            break;
        }
    }
}

// Updates the maximum value or regeneration rate of a selected resource.
void CharacterEditor::EditResourceStat(Resource& resource, const std::string& resourceName, const std::vector<Character>& characters)
{
    // Initialize Menu State
    bool isEditingResource = true;

    while (isEditingResource)
    {
        // Display Menu UI
        Utilities::ClearConsole();
        consoleUI_.DisplayResourceStatEditMenu(resource, resourceName);

        // Get User Selection
        int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 2);

        // Process Menu Selection
        switch (selection)
        {
        case 1:
        {
            // Store Previous Resource Values
            float previousMaxValue = resource.GetMaxValue();
            float previousCurrentValue = resource.GetCurrentValue();

            // Get New Maximum Value
            float newValue = Utilities::GetFloatInRange("Enter New Maximum Value: ", 0.0f, 999999.0f);

            // Check for Resource Changes
            if (newValue != previousMaxValue)
            {
                // Update Maximum Value and Replenish Resource
                resource.SetMaxValue(newValue);
                resource.SetCurrentValue(resource.GetMaxValue());

                // Save Characters
                if (saveManager_.SaveCharacters(characters))
                {
                    // Refresh Menu UI
                    Utilities::ClearConsole();
                    consoleUI_.DisplayResourceStatEditMenu(resource, resourceName);

                    // Display Result
                    ConsoleColor::Print(resourceName + " maximum value successfully updated.\n", ConsoleColor::Color::Green);                    
                }
                else
                {
                    // Restore Previous Resource Values
                    resource.SetMaxValue(previousMaxValue);
                    resource.SetCurrentValue(previousCurrentValue);
                    ConsoleColor::Print("\nUnable to save character data.\n", ConsoleColor::Color::Red);
                }
            }
            else
            {
                ConsoleColor::Print(resourceName + " maximum value remains unchanged.\n", ConsoleColor::Color::Gray);
            }

            Utilities::PauseConsole();
            break;
        }

        case 2:
        {
            // Store Previous Regeneration Rate
            float previousRegenRate = resource.GetRegenRate();

            // Get New Regeneration Rate
            float newValue = Utilities::GetFloatInRange("Enter New Regeneration Rate: ", 0.0f, 999999.0f);

            // Update Regeneration Rate
            resource.SetRegenRate(newValue);

            // Check for Resource Changes
            if (resource.GetRegenRate() != previousRegenRate)
            {
                // Save Characters
                if (saveManager_.SaveCharacters(characters))
                {
                    // Refresh Menu UI
                    Utilities::ClearConsole();
                    consoleUI_.DisplayResourceStatEditMenu(resource, resourceName);

                    // Display Result
                    ConsoleColor::Print(resourceName + " regeneration rate successfully updated.\n", ConsoleColor::Color::Green);
                }
                else
                {
                    // Restore Previous Regeneration Rate
                    resource.SetRegenRate(previousRegenRate);
                    ConsoleColor::Print("\nUnable to save character data.\n", ConsoleColor::Color::Red);
                }
            }
            else
            {
                ConsoleColor::Print(resourceName + " regeneration rate remains unchanged.\n", ConsoleColor::Color::Gray);
            }

            Utilities::PauseConsole();
            break;
        }

        case 0:
            isEditingResource = false;
            break;
        }
    }
}

//============================================================================================================================================================
//============================= ATTRIBUTE EDITING ============================================================================================================
//============================================================================================================================================================

// Allows the user to select which character attribute to edit.
void CharacterEditor::EditCharacterAttributes(Character& character, const std::vector<Character>& characters)
{
    // Initialize Menu State
    bool isEditingAttributes = true;

    while (isEditingAttributes)
    {
        // Display Menu UI
        Utilities::ClearConsole();
        consoleUI_.DisplayAttributeEditMenu();
        std::cout << "Selected Character: " << character.GetName() << "\n\n";

        // Get User Selection
        int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 6);

        // Process Menu Selection
        if (selection == 0)
        {
            isEditingAttributes = false;
        }
        else
        {
            EditCharacterAttribute(character, selection, characters);
        }
    }
}
// Retrieves and updates the selected character attribute.
// Retrieves and updates the selected character attribute.
void CharacterEditor::EditCharacterAttribute(Character& character, int selection, const std::vector<Character>& characters)
{
    // Prepare Attribute Information
    Utilities::ClearConsole();

    CharacterStats& stats = character.GetStats();

    std::string attributeName;
    float currentValue = 0.0f;

    // Retrieve Selected Attribute
    switch (selection)
    {
    case 1:
        attributeName = "Strength";
        currentValue = stats.GetStrength();
        break;

    case 2:
        attributeName = "Dexterity";
        currentValue = stats.GetDexterity();
        break;

    case 3:
        attributeName = "Intelligence";
        currentValue = stats.GetIntelligence();
        break;

    case 4:
        attributeName = "Vitality";
        currentValue = stats.GetVitality();
        break;

    case 5:
        attributeName = "Endurance";
        currentValue = stats.GetEndurance();
        break;

    case 6:
        attributeName = "Wisdom";
        currentValue = stats.GetWisdom();
        break;

    default:
        return;
    }

    // Display Selected Attribute
    consoleUI_.DisplayAttributeEdit(character, attributeName, currentValue);

    // Get New Attribute Value
    float newValue = Utilities::GetFloatInRange("Enter New Value: ", 0.0f, 999999.0f);

    // Check for Attribute Changes
    if (newValue == currentValue)
    {
        ConsoleColor::Print("\n" + attributeName + " remains unchanged.\n", ConsoleColor::Color::Gray);
        Utilities::PauseConsole();
        return;
    }

    // Store Previous Character Stats
    CharacterStats previousStats = stats;

    // Update Selected Attribute
    switch (selection)
    {
    case 1:
        stats.SetStrength(newValue);
        break;

    case 2:
        stats.SetDexterity(newValue);
        break;

    case 3:
        stats.SetIntelligence(newValue);
        break;

    case 4:
        stats.SetVitality(newValue);
        break;

    case 5:
        stats.SetEndurance(newValue);
        break;

    case 6:
        stats.SetWisdom(newValue);
        break;
    }

    // Save Characters
    if (saveManager_.SaveCharacters(characters))
    {
        // Display Result
        std::ostringstream message;
        message << "\n" << attributeName << " successfully updated from " << currentValue << " to " << newValue << ".\n";

        ConsoleColor::Print(message.str(), ConsoleColor::Color::Green);
    }
    else
    {
        // Restore Previous Character Stats
        stats = previousStats;
        ConsoleColor::Print("\nUnable to save character data.\n", ConsoleColor::Color::Red);
    }

    Utilities::PauseConsole();
}

//============================================================================================================================================================
//============================ RESOURCE MANAGEMENT ===========================================================================================================
//============================================================================================================================================================

// Allows the user to modify, regenerate, or restore character resources.
void CharacterEditor::ManageResources(Character& character, const std::vector<Character>& characters)
{
    // Initialize Menu State
    bool isManagingResources = true;

    // Retrieve Character Stats
    CharacterStats& stats = character.GetStats();

    while (isManagingResources)
    {
        // Display Menu UI
        Utilities::ClearConsole();
        consoleUI_.DisplayResourceManagementMenu();
        std::cout << "Selected Character: " << character.GetName() << "\n\n";

        // Get User Selection
        int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 5);

        // Store Previous Resource Values
        float previousHealth = stats.GetHealth().GetCurrentValue();
        float previousStamina = stats.GetStamina().GetCurrentValue();
        float previousMana = stats.GetMana().GetCurrentValue();

        // Process Menu Selection
        switch (selection)
        {
        case 1:
            ModifyResource(stats.GetHealth(), "Health", characters);
            break;

        case 2:
            ModifyResource(stats.GetStamina(), "Stamina", characters);
            break;

        case 3:
            ModifyResource(stats.GetMana(), "Mana", characters);
            break;

        case 4:
            // Regenerate All Resources
            stats.RegenerateResources();
            break;

        case 5:
            // Restore All Resources
            stats.RestoreAllResources();
            break;

        case 0:
            isManagingResources = false;
            break;
        }

        // Process All Resource Changes
        if (selection == 4 || selection == 5)
        {
            // Check for Resource Changes
            if (stats.GetHealth().GetCurrentValue() != previousHealth ||
                stats.GetStamina().GetCurrentValue() != previousStamina ||
                stats.GetMana().GetCurrentValue() != previousMana)
            {
                // Save Characters
                if (saveManager_.SaveCharacters(characters))
                {
                    // Display Result
                    if (selection == 4)
                    {
                        ConsoleColor::Print("All resources have been regenerated.\n", ConsoleColor::Color::Green);
                    }
                    else
                    {
                        ConsoleColor::Print("All resources have been fully restored.\n", ConsoleColor::Color::Green);
                    }
                }
                else
                {
                    // Restore Previous Resource Values
                    stats.GetHealth().SetCurrentValue(previousHealth);
                    stats.GetStamina().SetCurrentValue(previousStamina);
                    stats.GetMana().SetCurrentValue(previousMana);

                    ConsoleColor::Print("\nUnable to save character data.\n", ConsoleColor::Color::Red);
                }
            }
            else
            {
                ConsoleColor::Print("Resource values remain unchanged.\n", ConsoleColor::Color::Gray);
            }

            Utilities::PauseConsole();
        }
    }
}

// Handles individual resource modification and displays the resulting changes.
void CharacterEditor::ModifyResource(Resource& resource, const std::string& resourceName, const std::vector<Character>& characters)
{
    // Initialize Menu State
    bool isModifyingResource = true;

    while (isModifyingResource)
    {
        // Display Menu UI
        Utilities::ClearConsole();
        consoleUI_.DisplayResourceModificationMenu(resource, resourceName);

        // Get User Selection
        int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 4);

        // Store Previous Value for Result Reporting
        float previousValue = resource.GetCurrentValue();

        // Process Menu Selection
        switch (selection)
        {
        case 1:
        {
            // Get Amount to Add
            float amount = Utilities::GetFloatInRange("Enter Amount to Add: ", 0.0f, 999999.0f);

            // Restore Resource
            resource.RestoreResource(amount);
            break;
        }

        case 2:
        {
            // Get Amount to Remove
            float amount = Utilities::GetFloatInRange("Enter Amount to Remove: ", 0.0f, 999999.0f);

            // Reduce Resource
            resource.ModifyResource(-amount);
            break;
        }

        case 3:
            // Regenerate Resource
            resource.RegenerateResource();
            break;

        case 4:
            // Fully Restore Resource
            resource.SetCurrentValue(resource.GetMaxValue());
            break;

        case 0:
            isModifyingResource = false;
            break;
        }

        // Display Resource Changes Unless Returning to Previous Menu
        if (selection != 0)
        {
            float currentValue = resource.GetCurrentValue();

            // Check for Resource Changes
            if (currentValue != previousValue)
            {
                // Save Characters
                if (saveManager_.SaveCharacters(characters))
                {
                    // Refresh Menu UI
                    Utilities::ClearConsole();
                    consoleUI_.DisplayResourceModificationMenu(resource, resourceName);

                    // Determine Resource Change Color
                    ConsoleColor::Color color = ConsoleColor::Color::Gray;

                    if (currentValue > previousValue)
                    {
                        color = ConsoleColor::Color::Green;
                    }
                    else if (currentValue < previousValue)
                    {
                        color = ConsoleColor::Color::Red;
                    }

                    // Display Resource Changes
                    std::ostringstream message;
                    message << "\n" << resourceName << " changed from " << previousValue << " to " << currentValue << ".\n";

                    ConsoleColor::Print(message.str(), color);
                }
                else
                {
                    // Restore Previous Resource Value
                    resource.SetCurrentValue(previousValue);
                    ConsoleColor::Print("\nUnable to save character data.\n", ConsoleColor::Color::Red);
                }
            }
            else
            {
                ConsoleColor::Print("\n" + resourceName + " remains unchanged.\n", ConsoleColor::Color::Gray);
            }

            Utilities::PauseConsole();
        }
    }
}