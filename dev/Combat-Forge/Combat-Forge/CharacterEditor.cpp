#include <iostream>
#include <sstream>
#include <string>
#include "CharacterEditor.h"
#include "Utilities.h"
#include "ConsoleColor.h"

// Manages changes to existing characters.
// Allows users to edit character names, resources, and attributes.
// Works with ConsoleUI and Utilities to display menus and receive user input.

//============================================================================================================================================================
//================================ CONSTRUCTOR ===============================================================================================================
//============================================================================================================================================================

CharacterEditor::CharacterEditor(ConsoleUI& consoleUI) :
    consoleUI_(consoleUI)
{}

//============================================================================================================================================================
//============================= CHARACTER EDITING ============================================================================================================
//============================================================================================================================================================

// Displays the character editing menu and handles user selections.
bool CharacterEditor::EditCharacter(Character& character)
{
    // Initialize Menu State
    bool isEditingCharacter = true;
    bool hasChanges = false;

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
            if (EditCharacterName(character))
            {
                hasChanges = true;
            }
            break;

        case 2:
            if (EditResourceStats(character))
            {
                hasChanges = true;
            }
            break;

        case 3:
            if (EditCharacterAttributes(character))
            {
                hasChanges = true;
            }
            break;

        case 0:
            isEditingCharacter = false;
            break;
        }
    }
    return hasChanges;
}

// Updates the selected character's name.
bool CharacterEditor::EditCharacterName(Character& character)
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

    // Display Result
    ConsoleColor::Print("\nCharacter name successfully updated to " + character.GetName() + ".\n", ConsoleColor::Color::Green);

    Utilities::PauseConsole();

    return character.GetName() != previousName;
}

//============================================================================================================================================================
//=========================== RESOURCE STAT EDITING ==========================================================================================================
//============================================================================================================================================================

// Allows the user to select which resource stats to edit.
bool CharacterEditor::EditResourceStats(Character& character)
{
    // Initialize Menu State
    bool isEditingResources = true;
    bool hasChanges = false;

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
            if (EditResourceStat(stats.GetHealth(), "Health"))
            {
                hasChanges = true;
            }
            break;

        case 2:
            if (EditResourceStat(stats.GetStamina(), "Stamina"))
            {
                hasChanges = true;
            }
            break;

        case 3:
            if (EditResourceStat(stats.GetMana(), "Mana"))
            {
                hasChanges = true;
            }
            break;

        case 0:
            isEditingResources = false;
            break;
        }
    }
    return hasChanges;
}

// Updates the maximum value or regeneration rate of a selected resource.
bool CharacterEditor::EditResourceStat(Resource& resource, const std::string& resourceName)
{
    // Initialize Menu State
    bool isEditingResource = true;
    bool hasChanges = false;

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

            // Update Maximum Value
            resource.SetMaxValue(newValue);

            // Check for Resource Changes
            if (resource.GetMaxValue() != previousMaxValue || resource.GetCurrentValue() != previousCurrentValue)
            {
                hasChanges = true;
            }

            // Display Result
            ConsoleColor::Print(resourceName + " maximum value successfully updated.\n", ConsoleColor::Color::Green);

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
                hasChanges = true;
            }

            // Display Result
            ConsoleColor::Print(resourceName + " regeneration rate successfully updated.\n", ConsoleColor::Color::Green);

            Utilities::PauseConsole();
            break;
        }

        case 0:
            isEditingResource = false;
            break;
        }
    }

    return hasChanges;
}

//============================================================================================================================================================
//============================= ATTRIBUTE EDITING ============================================================================================================
//============================================================================================================================================================

// Allows the user to select which character attribute to edit.
bool CharacterEditor::EditCharacterAttributes(Character& character)
{
    // Initialize Menu State
    bool isEditingAttributes = true;
    bool hasChanges = false;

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
            if (EditCharacterAttribute(character, selection))
            {
                hasChanges = true;
            }
        }
    }

    return hasChanges;
}

// Retrieves and updates the selected character attribute.
bool CharacterEditor::EditCharacterAttribute(Character& character, int selection)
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
        return false;
    }

    // Display Selected Attribute
    consoleUI_.DisplayAttributeEdit(character, attributeName, currentValue);

    // Get New Attribute Value
    float newValue = Utilities::GetFloatInRange("Enter New Value: ", 0.0f, 999999.0f);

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

    // Display Result
    std::ostringstream message;
    message << "\n" << attributeName << " successfully updated from " << currentValue << " to " << newValue << ".\n";

    ConsoleColor::Print(message.str(), ConsoleColor::Color::Green);

    Utilities::PauseConsole();

    return newValue != currentValue;
}

//============================================================================================================================================================
//============================ RESOURCE MANAGEMENT ===========================================================================================================
//============================================================================================================================================================

// Allows the user to modify, regenerate, or restore character resources.
bool CharacterEditor::ManageResources(Character& character)
{
    // Initialize Menu State
    bool isManagingResources = true;
    bool hasChanges = false;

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
            if (ModifyResource(stats.GetHealth(), "Health"))
            {
                hasChanges = true;
            }
            break;

        case 2:
            if (ModifyResource(stats.GetStamina(), "Stamina"))
            {
                hasChanges = true;
            }
            break;

        case 3:
            if (ModifyResource(stats.GetMana(), "Mana"))
            {
                hasChanges = true;
            }
            break;

        case 4:
            // Regenerate All Resources
            stats.RegenerateResources();

            // Check for Resource Changes
            if (stats.GetHealth().GetCurrentValue() != previousHealth ||
                stats.GetStamina().GetCurrentValue() != previousStamina ||
                stats.GetMana().GetCurrentValue() != previousMana)
            {
                hasChanges = true;
            }

            // Display Result
            ConsoleColor::Print("All resources have been regenerated.\n", ConsoleColor::Color::Green);

            Utilities::PauseConsole();
            break;

        case 5:
            // Restore All Resources
            stats.RestoreAllResources();

            // Check for Resource Changes
            if (stats.GetHealth().GetCurrentValue() != previousHealth ||
                stats.GetStamina().GetCurrentValue() != previousStamina ||
                stats.GetMana().GetCurrentValue() != previousMana)
            {
                hasChanges = true;
            }

            // Display Result
            ConsoleColor::Print("All resources have been fully restored.\n", ConsoleColor::Color::Green);

            Utilities::PauseConsole();
            break;

        case 0:
            isManagingResources = false;
            break;
        }
    }

    return hasChanges;
}

// Handles individual resource modification and displays the resulting changes.
bool CharacterEditor::ModifyResource(Resource& resource, const std::string& resourceName)
{
    // Initialize Menu State
    bool isModifyingResource = true;
    bool hasChanges = false;

    while (isModifyingResource)
    {
        // Display Menu UI
        Utilities::ClearConsole();
        consoleUI_.DisplayResourceModificationMenu(resource, resourceName);

        // Get User Selection
        int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 5);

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
        {
            // Get Amount to Consume
            float amount = Utilities::GetFloatInRange("Enter Amount to Consume: ", 0.0f, 999999.0f);

            // Attempt Resource Consumption and Display Result
            if (resource.ConsumeResource(amount))
            {
                ConsoleColor::Print(resourceName + " successfully consumed.\n", ConsoleColor::Color::Green);
            }
            else
            {
                ConsoleColor::Print("Insufficient " + resourceName + ".\n", ConsoleColor::Color::Yellow);
            }
            break;
        }
        case 4:
            // Regenerate Resource
            resource.RegenerateResource();
            break;
        case 5:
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
                hasChanges = true;
            }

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

            Utilities::PauseConsole();
        }
    }

    return hasChanges;
}