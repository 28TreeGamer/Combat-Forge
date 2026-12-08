#include "ConsoleUI.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

// Defines the functions declared in ConsoleUI.h.
// The ConsoleUI class is responsible for displaying menus, character information, resource values, attributes, and combat information.
// The class receives information from CharacterManager Class, CharacterEditor Class, and CombatManager Class without modifying the original characters.
// The class displays character editing menus, resource management menus, combat status, current turns, recent combat actions, and final combat outcomes.
// This class does not store characters, modify character statistics, validate user input, or control combat simulations.
// Its main purpose is to keep the application's visual presentation separate from its underlying functionality.

//==============================================================================
//================================= MAIN MENU ==================================
//==============================================================================

// Displays the main application menu.
void ConsoleUI::DisplayMainMenu() const
{
    // Main Menu Header
    std::cout << "========================================================\n";
    std::cout << "       /\\\n";
    std::cout << "       ||                                 /\\\n";
    std::cout << "       ||                                /  \\\n";
    std::cout << "       ||                               /    \\\n";
    std::cout << "       ||    C O M B A T  F O R G E    /  *   \\\n";
    std::cout << "       ||         By Chase Green      /    )   \\\n";
    std::cout << "    ___||___                         / *        \\\n";
    std::cout << "    \\______/                        /====[ ]=====\\\n";
    std::cout << "       ||                       ___/______________\\___\n";
    std::cout << "       ||                      (______________________)\n";
    std::cout << "       ()\n";
    std::cout << "========================================================\n\n";

    // Main Menu Options
    std::cout << "1. Create Character\n";
    std::cout << "2. View All Characters\n";
    std::cout << "3. Select Character\n";
    std::cout << "4. Remove Character\n";
    std::cout << "5. Combat Simulation\n";
    std::cout << "6. Run System Tests\n";
    std::cout << "0. Exit\n\n";
    std::cout << "========================================================\n";
}

//==============================================================================
//============================== CHARACTER MENUS ===============================
//==============================================================================

// Displays the available character classes.
void ConsoleUI::DisplayCharacterClassMenu() const
{
    std::cout << "==================================\n";
    std::cout << "         CHARACTER CLASS\n";
    std::cout << "==================================\n\n";

    std::cout << "Would you like to assign a class?\n\n";

    std::cout << "1. Custom\n";
    std::cout << "2. Warrior\n";
    std::cout << "3. Mage\n";
    std::cout << "4. Ranger\n";
    std::cout << "0. No Class\n\n";

    std::cout << "==================================\n";
}

// Displays the available character management options.
void ConsoleUI::DisplayCharacterMenu() const
{
    std::cout << "==================================\n";
    std::cout << "          CHARACTER MENU\n";
    std::cout << "==================================\n\n";

    std::cout << "1. View Character Stats\n";
    std::cout << "2. Edit Character\n";
    std::cout << "3. Modify Resources\n";
    std::cout << "0. Return to Main Menu\n\n";

    std::cout << "==================================\n";
}

// Displays the available character editing options.
void ConsoleUI::DisplayCharacterEditMenu() const
{
    std::cout << "==================================\n";
    std::cout << "          EDIT CHARACTER\n";
    std::cout << "==================================\n\n";

    std::cout << "1. Edit Name\n";
    std::cout << "2. Edit Resource Stats\n";
    std::cout << "3. Edit Attributes\n";
    std::cout << "0. Return to Character Menu\n\n";

    std::cout << "==================================\n";
}

//==============================================================================
//============================= CHARACTER DISPLAY ==============================
//==============================================================================

// Displays all stored characters and their assigned classes.
void ConsoleUI::DisplayCharacterList(const std::vector<Character>& characters) const
{
    std::cout << "===== ALL CHARACTERS =====\n\n";

    // Check Character Availability
    if (characters.empty())
    {
        std::cout << "No characters have been created.\n";
        return;
    }

    // Display Stored Characters
    for (std::size_t i = 0; i < characters.size(); i++)
    {
        const Character& character = characters[i];

        std::cout << i + 1 << ". " << character.GetName() << " - ";

        if (character.GetCharacterClass() == CharacterClass::None)
        {
            std::cout << "No Class\n";
        }
        else
        {
            std::cout << character.GetClassName() << " Class\n";
        }
    }

    // Display Character Count
    std::cout << "\nTotal Characters: " << characters.size() << "\n";
}

// Displays the selected character's information, resources, and attributes.
void ConsoleUI::DisplayCharacterStats(const Character& character) const
{
    // Retrieve Character Stats
    const CharacterStats& stats = character.GetStats();

    // Display Character Information
    std::cout << "===== CHARACTER STATS =====\n\n";
    std::cout << "Name: " << character.GetName() << "\n";
    std::cout << "Class: " << character.GetClassName() << "\n\n";

    // Display Resources
    std::cout << "===== RESOURCES =====\n";
    std::cout << "Health: " << stats.GetHealth().GetCurrentValue() << " / " << stats.GetHealth().GetMaxValue() << "\n";
    std::cout << "Stamina: " << stats.GetStamina().GetCurrentValue() << " / " << stats.GetStamina().GetMaxValue() << "\n";
    std::cout << "Mana: " << stats.GetMana().GetCurrentValue() << " / " << stats.GetMana().GetMaxValue() << "\n\n";

    // Display Attributes
    std::cout << "===== ATTRIBUTES =====\n";
    std::cout << "Strength: " << stats.GetStrength() << "\n";
    std::cout << "Dexterity: " << stats.GetDexterity() << "\n";
    std::cout << "Intelligence: " << stats.GetIntelligence() << "\n";
    std::cout << "Vitality: " << stats.GetVitality() << "\n";
    std::cout << "Endurance: " << stats.GetEndurance() << "\n";
    std::cout << "Wisdom: " << stats.GetWisdom() << "\n";
}

// Displays the selected character's current name before editing.
void ConsoleUI::DisplayCharacterNameEdit(const Character& character) const
{
    std::cout << "===== EDIT CHARACTER NAME =====\n\n";
    std::cout << "Current Name: " << character.GetName() << "\n";
}

//==============================================================================
//=============================== RESOURCE MENUS ===============================
//==============================================================================

// Displays the available resource stat editing options.
void ConsoleUI::DisplayResourceStatsEditMenu() const
{
    std::cout << "==================================\n";
    std::cout << "       EDIT RESOURCE STATS\n";
    std::cout << "==================================\n\n";

    std::cout << "1. Edit Health\n";
    std::cout << "2. Edit Stamina\n";
    std::cout << "3. Edit Mana\n";
    std::cout << "0. Return to Edit Character\n\n";

    std::cout << "==================================\n";
}

// Displays the selected resource's statistics and available editing options.
void ConsoleUI::DisplayResourceStatEditMenu(const Resource& resource, const std::string& resourceName) const
{
    // Display Resource Information
    std::cout << "===== EDIT " << resourceName << " =====\n\n";
    std::cout << "Current Value: " << resource.GetCurrentValue() << "\n";
    std::cout << "Maximum Value: " << resource.GetMaxValue() << "\n";
    std::cout << "Regeneration Rate: " << resource.GetRegenRate() << "\n\n";

    // Display Menu Options
    std::cout << "1. Edit Maximum Value\n";
    std::cout << "2. Edit Regeneration Rate\n";
    std::cout << "0. Return to Resource Stats\n\n";
}

// Displays the available resource management options.
void ConsoleUI::DisplayResourceManagementMenu() const
{
    std::cout << "==================================\n";
    std::cout << "         MODIFY RESOURCES\n";
    std::cout << "==================================\n\n";

    std::cout << "1. Modify Health\n";
    std::cout << "2. Modify Stamina\n";
    std::cout << "3. Modify Mana\n";
    std::cout << "4. Regenerate All Resources\n";
    std::cout << "5. Restore All Resources\n";
    std::cout << "0. Return to Character Menu\n\n";

    std::cout << "==================================\n";
}

// Displays the selected resource's information and available modification options.
void ConsoleUI::DisplayResourceModificationMenu(const Resource& resource, const std::string& resourceName) const
{
    // Display Resource Information
    std::cout << "===== MODIFY " << resourceName << " =====\n\n";
    std::cout << "Current Value: " << resource.GetCurrentValue() << "\n";
    std::cout << "Maximum Value: " << resource.GetMaxValue() << "\n";
    std::cout << "Regeneration Rate: " << resource.GetRegenRate() << "\n\n";

    // Display Menu Options
    std::cout << "1. Add " << resourceName << "\n";
    std::cout << "2. Remove " << resourceName << "\n";
    std::cout << "3. Consume " << resourceName << "\n";
    std::cout << "4. Regenerate " << resourceName << "\n";
    std::cout << "5. Fully Restore " << resourceName << "\n";
    std::cout << "0. Return to Modify Resources\n\n";
}

//==============================================================================
//============================== ATTRIBUTE MENUS ===============================
//==============================================================================

// Displays the available character attribute editing options.
void ConsoleUI::DisplayAttributeEditMenu() const
{
    std::cout << "==================================\n";
    std::cout << "         EDIT ATTRIBUTES\n";
    std::cout << "==================================\n\n";

    std::cout << "1. Edit Strength\n";
    std::cout << "2. Edit Dexterity\n";
    std::cout << "3. Edit Intelligence\n";
    std::cout << "4. Edit Vitality\n";
    std::cout << "5. Edit Endurance\n";
    std::cout << "6. Edit Wisdom\n";
    std::cout << "0. Return to Edit Character\n\n";

    std::cout << "==================================\n";
}

// Displays the selected character attribute and its current value.
void ConsoleUI::DisplayAttributeEdit(const Character& character, const std::string& attributeName, float currentValue) const
{
    std::cout << "===== EDIT ATTRIBUTE =====\n\n";
    std::cout << "Character: " << character.GetName() << "\n";
    std::cout << "Attribute: " << attributeName << "\n";
    std::cout << "Current Value: " << currentValue << "\n\n";
}

//==============================================================================
//================================ COMBAT MENUS ================================
//==============================================================================

// Displays the available combat simulation modes.
void ConsoleUI::DisplayCombatSimulationMenu() const
{
    std::cout << "==================================\n";
    std::cout << "        COMBAT SIMULATION\n";
    std::cout << "==================================\n\n";

    std::cout << "1. Character vs. Character (2 Player)\n";
    std::cout << "2. Character vs. Character (AI)\n";
    std::cout << "3. Character vs. Random Opponent (AI)\n";
    std::cout << "0. Return to Main Menu\n\n";

    std::cout << "==================================\n";
}

// Displays the available actions during a combat turn.
void ConsoleUI::DisplayCombatActionMenu() const
{
    std::cout << "\n";

    std::cout << "1. Physical Attack\n";
    std::cout << "2. Magical Attack\n";
    std::cout << "3. Heal\n";
    std::cout << "4. Pass Turn\n";
    std::cout << "0. End Combat Simulation\n\n";

    std::cout << std::string(70, '=') << "\n";
}

//==============================================================================
//=============================== COMBAT DISPLAY ===============================
//==============================================================================

// Displays both combat participants' information, resources, and attributes.
void ConsoleUI::DisplayCombatStatus(const Character& firstCharacter, const Character& secondCharacter) const
{
    // Retrieve Character Stats
    const CharacterStats& firstStats = firstCharacter.GetStats();
    const CharacterStats& secondStats = secondCharacter.GetStats();

    const int columnWidth = 35;

    // Resource Formatting
    auto formatResource = [](const Resource& resource)
        {
            std::ostringstream output;

            output << resource.GetCurrentValue() << " / " << resource.GetMaxValue();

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
    auto displayRow = [columnWidth](const std::string& left, const std::string& right)
        {
            std::cout << std::left
                << std::setw(columnWidth)
                << left.substr(0, columnWidth - 1)
                << std::right
                << std::setw(columnWidth)
                << right.substr(0, columnWidth - 1)
                << "\n";
        };

    // Combat Header
    std::cout << std::string(70, '=') << "\n";
    std::cout << "                          COMBAT SIMULATION\n";
    std::cout << std::string(70, '=') << "\n\n";

    // Character Information
    displayRow(firstCharacter.GetName(), secondCharacter.GetName());
    displayRow("Class: " + firstCharacter.GetClassName(), "Class: " + secondCharacter.GetClassName());

    std::cout << std::string(70, '-') << "\n\n";

    // Display Resources
    displayRow("Health: " + formatResource(firstStats.GetHealth()), "Health: " + formatResource(secondStats.GetHealth()));
    displayRow("Stamina: " + formatResource(firstStats.GetStamina()), "Stamina: " + formatResource(secondStats.GetStamina()));
    displayRow("Mana: " + formatResource(firstStats.GetMana()), "Mana: " + formatResource(secondStats.GetMana()));

    std::cout << "\n";

    // Display Attributes
    displayRow("Strength: " + formatAttribute(firstStats.GetStrength()), "Strength: " + formatAttribute(secondStats.GetStrength()));
    displayRow("Dexterity: " + formatAttribute(firstStats.GetDexterity()), "Dexterity: " + formatAttribute(secondStats.GetDexterity()));
    displayRow("Intelligence: " + formatAttribute(firstStats.GetIntelligence()), "Intelligence: " + formatAttribute(secondStats.GetIntelligence()));
    displayRow("Vitality: " + formatAttribute(firstStats.GetVitality()), "Vitality: " + formatAttribute(secondStats.GetVitality()));
    displayRow("Endurance: " + formatAttribute(firstStats.GetEndurance()), "Endurance: " + formatAttribute(secondStats.GetEndurance()));
    displayRow("Wisdom: " + formatAttribute(firstStats.GetWisdom()), "Wisdom: " + formatAttribute(secondStats.GetWisdom()));

    std::cout << "\n" << std::string(70, '=') << "\n";

    // Reset Console Alignment
    std::cout << std::left;
}

// Displays the current combat round and active character.
void ConsoleUI::DisplayCombatTurn(int round, const Character& currentCharacter) const
{
    std::cout << "Round: " << round << "\n";
    std::cout << "Current Turn: " << currentCharacter.GetName() << "\n";
    std::cout << std::string(70, '-') << "\n";
}

// Displays the most recent combat action performed by each participant.
void ConsoleUI::DisplayCombatActions(const std::string& firstCharacterAction, const std::string& secondCharacterAction) const
{
    std::cout << "RECENT COMBAT ACTIONS\n\n";
    std::cout << firstCharacterAction << "\n";
    std::cout << secondCharacterAction << "\n";
    std::cout << std::string(70, '=') << "\n";
}

// Displays the winner, defeated character, or manual combat termination.
void ConsoleUI::DisplayCombatOutcome(const Character& firstCharacter, const Character& secondCharacter) const
{
    std::cout << "COMBAT OUTCOME\n";
    std::cout << std::string(70, '-') << "\n";

    // Display Combat Result
    if (firstCharacter.IsDefeated())
    {
        std::cout << "Winner: " << secondCharacter.GetName() << "\n";
        std::cout << "Defeated: " << firstCharacter.GetName() << "\n";
    }
    else if (secondCharacter.IsDefeated())
    {
        std::cout << "Winner: " << firstCharacter.GetName() << "\n";
        std::cout << "Defeated: " << secondCharacter.GetName() << "\n";
    }
    else
    {
        std::cout << "Combat simulation ended manually.\n";
        std::cout << "No winner was determined.\n";
    }

    std::cout << std::string(70, '=') << "\n";
}