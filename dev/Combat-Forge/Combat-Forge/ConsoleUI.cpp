#include "ConsoleUI.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>

// Main Menu
void ConsoleUI::DisplayMainMenu() const
{
    // Main Menu Header
    std::cout << "========================================================" << std::endl;
    std::cout << "       /\\" << std::endl;
    std::cout << "       ||                                 /\\" << std::endl;
    std::cout << "       ||                                /  \\" << std::endl;
    std::cout << "       ||                               /    \\" << std::endl;
    std::cout << "       ||    C O M B A T  F O R G E    /  *   \\" << std::endl;
    std::cout << "       ||         By Chase Green      /    )   \\" << std::endl;
    std::cout << "    ___||___                         / *        \\" << std::endl;
    std::cout << "    \\______/                        /====[ ]=====\\" << std::endl;
    std::cout << "       ||                       ___/______________\\___" << std::endl;
    std::cout << "       ||                      (______________________)" << std::endl;
    std::cout << "       ()" << std::endl;
    std::cout << "========================================================" << std::endl;
    std::cout << std::endl;

    // Main Menu Options
    std::cout << "1. Create Character" << std::endl;
    std::cout << "2. View All Characters" << std::endl;
    std::cout << "3. Select Character" << std::endl;
    std::cout << "4. Remove Character" << std::endl;
    std::cout << "5. Combat Simulation" << std::endl;
    std::cout << "6. Run System Tests" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << std::endl;
    std::cout << "========================================================" << std::endl;
}

// Character Menus
void ConsoleUI::DisplayCharacterClassMenu() const
{
    std::cout << "==================================" << std::endl;
    std::cout << "         CHARACTER CLASS" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << std::endl;

    std::cout << "Would you like to assign a class?"
        << std::endl;

    std::cout << std::endl;

    std::cout << "1. Custom" << std::endl;
    std::cout << "2. Warrior" << std::endl;
    std::cout << "3. Mage" << std::endl;
    std::cout << "4. Ranger" << std::endl;
    std::cout << "0. No Class" << std::endl;

    std::cout << std::endl;
    std::cout << "==================================" << std::endl;
}

void ConsoleUI::DisplayCharacterMenu() const
{
    std::cout << "==================================" << std::endl;
    std::cout << "          CHARACTER MENU" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << std::endl;

    std::cout << "1. View Character Stats" << std::endl;
    std::cout << "2. Edit Character" << std::endl;
    std::cout << "3. Modify Resources" << std::endl;
    std::cout << "0. Return to Main Menu" << std::endl;

    std::cout << std::endl;
    std::cout << "==================================" << std::endl;
}

void ConsoleUI::DisplayCharacterEditMenu() const
{
    std::cout << "==================================" << std::endl;
    std::cout << "          EDIT CHARACTER" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << std::endl;

    std::cout << "1. Edit Name" << std::endl;
    std::cout << "2. Edit Resource Stats" << std::endl;
    std::cout << "3. Edit Attributes" << std::endl;
    std::cout << "0. Return to Character Menu" << std::endl;

    std::cout << std::endl;
    std::cout << "==================================" << std::endl;
}

// Resource Menus
void ConsoleUI::DisplayResourceStatsEditMenu() const
{
    std::cout << "==================================" << std::endl;
    std::cout << "       EDIT RESOURCE STATS" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << std::endl;

    std::cout << "1. Edit Health" << std::endl;
    std::cout << "2. Edit Stamina" << std::endl;
    std::cout << "3. Edit Mana" << std::endl;
    std::cout << "0. Return to Edit Character" << std::endl;

    std::cout << std::endl;
    std::cout << "==================================" << std::endl;
}

void ConsoleUI::DisplayResourceManagementMenu() const
{
    std::cout << "==================================" << std::endl;
    std::cout << "         MODIFY RESOURCES" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << std::endl;

    std::cout << "1. Modify Health" << std::endl;
    std::cout << "2. Modify Stamina" << std::endl;
    std::cout << "3. Modify Mana" << std::endl;
    std::cout << "4. Regenerate All Resources" << std::endl;
    std::cout << "5. Restore All Resources" << std::endl;
    std::cout << "0. Return to Character Menu" << std::endl;

    std::cout << std::endl;
    std::cout << "==================================" << std::endl;
}

// Attribute Menu
void ConsoleUI::DisplayAttributeEditMenu() const
{
    std::cout << "==================================" << std::endl;
    std::cout << "         EDIT ATTRIBUTES" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << std::endl;

    std::cout << "1. Edit Strength" << std::endl;
    std::cout << "2. Edit Dexterity" << std::endl;
    std::cout << "3. Edit Intelligence" << std::endl;
    std::cout << "4. Edit Vitality" << std::endl;
    std::cout << "5. Edit Endurance" << std::endl;
    std::cout << "6. Edit Wisdom" << std::endl;
    std::cout << "0. Return to Edit Character" << std::endl;

    std::cout << std::endl;
    std::cout << "==================================" << std::endl;
}

// Combat Menus
void ConsoleUI::DisplayCombatSimulationMenu() const
{
    std::cout << "==================================" << std::endl;
    std::cout << "        COMBAT SIMULATION" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << std::endl;

    std::cout << "1. Character vs. Character (2 Player)"
        << std::endl;

    std::cout << "2. Character vs. Character (AI)"
        << std::endl;

    std::cout << "3. Character vs. Random Opponent (AI)"
        << std::endl;

    std::cout << "0. Return to Main Menu" << std::endl;

    std::cout << std::endl;
    std::cout << "==================================" << std::endl;
}

void ConsoleUI::DisplayCombatActionMenu() const
{
    std::cout << std::endl;

    std::cout << "1. Physical Attack" << std::endl;
    std::cout << "2. Magical Attack" << std::endl;
    std::cout << "3. Heal" << std::endl;
    std::cout << "4. Pass Turn" << std::endl;
    std::cout << "0. End Combat Simulation" << std::endl;

    std::cout << std::endl;
    std::cout << std::string(70, '=') << std::endl;
}

// Combat Display
void ConsoleUI::DisplayCombatStatus(
    const Character& firstCharacter,
    const Character& secondCharacter) const
{
    const CharacterStats& firstStats =
        firstCharacter.GetStats();

    const CharacterStats& secondStats =
        secondCharacter.GetStats();

    const int columnWidth = 35;

    // Resource Formatting
    auto formatResource = [](const Resource& resource)
        {
            std::ostringstream output;

            output << resource.GetCurrentValue()
                << " / "
                << resource.GetMaxValue();

            return output.str();
        };

    // Attribute Formatting
    auto formatAttribute = [](float value)
        {
            std::ostringstream output;

            output << value;

            return output.str();
        };

    // Column Formatting
    auto displayRow = [columnWidth](
        const std::string& left,
        const std::string& right)
        {
            std::cout << std::left
                << std::setw(columnWidth)
                << left.substr(0, columnWidth - 1)
                << std::right
                << std::setw(columnWidth)
                << right.substr(0, columnWidth - 1)
                << std::endl;
        };

    // Combat Header
    std::cout << std::string(70, '=') << std::endl;

    std::cout << "                          COMBAT SIMULATION"
        << std::endl;

    std::cout << std::string(70, '=') << std::endl;
    std::cout << std::endl;

    // Character Information
    displayRow(
        firstCharacter.GetName(),
        secondCharacter.GetName());

    displayRow(
        "Class: " + firstCharacter.GetClassName(),
        "Class: " + secondCharacter.GetClassName());

    std::cout << std::string(70, '-') << std::endl;
    std::cout << std::endl;

    // Resources
    displayRow(
        "Health: " + formatResource(firstStats.GetHealth()),
        "Health: " + formatResource(secondStats.GetHealth()));

    displayRow(
        "Stamina: " + formatResource(firstStats.GetStamina()),
        "Stamina: " + formatResource(secondStats.GetStamina()));

    displayRow(
        "Mana: " + formatResource(firstStats.GetMana()),
        "Mana: " + formatResource(secondStats.GetMana()));

    std::cout << std::endl;

    // Attributes
    displayRow(
        "Strength: " + formatAttribute(firstStats.GetStrength()),
        "Strength: " + formatAttribute(secondStats.GetStrength()));

    displayRow(
        "Dexterity: " + formatAttribute(firstStats.GetDexterity()),
        "Dexterity: " + formatAttribute(secondStats.GetDexterity()));

    displayRow(
        "Intelligence: " + formatAttribute(firstStats.GetIntelligence()),
        "Intelligence: " + formatAttribute(secondStats.GetIntelligence()));

    displayRow(
        "Vitality: " + formatAttribute(firstStats.GetVitality()),
        "Vitality: " + formatAttribute(secondStats.GetVitality()));

    displayRow(
        "Endurance: " + formatAttribute(firstStats.GetEndurance()),
        "Endurance: " + formatAttribute(secondStats.GetEndurance()));

    displayRow(
        "Wisdom: " + formatAttribute(firstStats.GetWisdom()),
        "Wisdom: " + formatAttribute(secondStats.GetWisdom()));

    std::cout << std::endl;
    std::cout << std::string(70, '=') << std::endl;

    // Reset Console Alignment
    std::cout << std::left;
}