#include "ConsoleUI.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Character.h"
#include "CharacterStats.h"
#include "Resource.h"
#include "EnumLibrary.h"
#include "CombatSystem.h"
#include "ConsoleColor.h"

// Manages the visual presentation of the program.
// Displays menus, character information, resource bars, and combat results.
// Uses ConsoleColor to format console text.

//============================================================================================================================================================
//================================= MAIN MENU ================================================================================================================
//============================================================================================================================================================

// Displays the main program menu.
void ConsoleUI::DisplayMainMenu() const
{
    // Main Menu Header
    ConsoleColor::Print("========================================================\n",   ConsoleColor::Color::Gray);
    ConsoleColor::Print("       /\\\n",                                                 ConsoleColor::Color::Cyan);
    ConsoleColor::Print("       ||                                 /\\\n",              ConsoleColor::Color::Cyan);
    ConsoleColor::Print("       ||                                /  \\\n",             ConsoleColor::Color::Cyan);
    ConsoleColor::Print("       ||                               /    \\\n",            ConsoleColor::Color::Cyan);
    ConsoleColor::Print("       ||    C O M B A T  F O R G E    /  *   \\\n",           ConsoleColor::Color::Cyan);
    ConsoleColor::Print("       ||         By Chase Green      /    )   \\\n",          ConsoleColor::Color::Cyan);
    ConsoleColor::Print("    ___||___                         / *        \\\n",         ConsoleColor::Color::Cyan);
    ConsoleColor::Print("    \\______/                        /====[ ]=====\\\n",       ConsoleColor::Color::Cyan);
    ConsoleColor::Print("       ||                       ___/______________\\___\n",    ConsoleColor::Color::Cyan);
    ConsoleColor::Print("       ||                      (______________________)\n",    ConsoleColor::Color::Cyan);
    ConsoleColor::Print("       ()\n",                                                  ConsoleColor::Color::Cyan);
    ConsoleColor::Print("========================================================\n\n", ConsoleColor::Color::Gray);

    // Main Menu Options
    std::cout << "1. Create Character\n";
    std::cout << "2. View All Characters\n";
    std::cout << "3. Select Character\n";
    std::cout << "4. Remove Character\n";
    std::cout << "5. Combat Simulation\n";
    std::cout << "6. Mass Combat Simulation\n";
    ConsoleColor::Print("0. Exit\n\n",                                                  ConsoleColor::Color::Gray);

    ConsoleColor::Print("========================================================\n",   ConsoleColor::Color::Gray);
}

//============================================================================================================================================================
//============================== CHARACTER MENUS =============================================================================================================
//============================================================================================================================================================

// Displays the available character classes.
void ConsoleUI::DisplayCharacterClassMenu() const
{
    ConsoleColor::Print("==================================\n",     ConsoleColor::Color::Gray);
    ConsoleColor::Print("         CHARACTER CLASS\n",               ConsoleColor::Color::Cyan);
    ConsoleColor::Print("==================================\n\n",   ConsoleColor::Color::Gray);

    std::cout << "Would you like to assign a class?\n\n";
    std::cout << "1. Custom\n";
    std::cout << "2. Warrior\n";
    std::cout << "3. Mage\n";
    std::cout << "4. Ranger\n";
    std::cout << "5. No Class\n";
    ConsoleColor::Print("0. Cancel Character Creation\n\n",         ConsoleColor::Color::Gray);

    ConsoleColor::Print("==================================\n",     ConsoleColor::Color::Gray);
}

// Displays the available character management options.
void ConsoleUI::DisplayCharacterMenu() const
{
    ConsoleColor::Print("==================================\n",     ConsoleColor::Color::Gray);
    ConsoleColor::Print("          CHARACTER MENU\n",               ConsoleColor::Color::Cyan);
    ConsoleColor::Print("==================================\n\n",   ConsoleColor::Color::Gray);

    std::cout << "1. View Character Stats\n";
    std::cout << "2. Edit Character\n";
    std::cout << "3. Modify Resources\n";
    ConsoleColor::Print("0. Return to Main Menu\n\n",               ConsoleColor::Color::Gray);

    ConsoleColor::Print("==================================\n",     ConsoleColor::Color::Gray);
}

// Displays the available character editing options.
void ConsoleUI::DisplayCharacterEditMenu() const
{
    ConsoleColor::Print("==================================\n",     ConsoleColor::Color::Gray);
    ConsoleColor::Print("          EDIT CHARACTER\n",               ConsoleColor::Color::Cyan);
    ConsoleColor::Print("==================================\n\n",   ConsoleColor::Color::Gray);

    std::cout << "1. Edit Name\n";
    std::cout << "2. Edit Resource Stats\n";
    std::cout << "3. Edit Attributes\n";
    ConsoleColor::Print("0. Return to Character Menu\n\n",          ConsoleColor::Color::Gray);

    ConsoleColor::Print("==================================\n",     ConsoleColor::Color::Gray);
}

//============================================================================================================================================================
//============================= CHARACTER DISPLAY ============================================================================================================
//============================================================================================================================================================

// Displays all stored characters, their assigned classes, and combat records.
void ConsoleUI::DisplayCharacterList(const std::vector<Character>& characters) const
{
    ConsoleColor::Print("==================================\n",     ConsoleColor::Color::Gray);
    ConsoleColor::Print("========= ALL CHARACTERS =========\n",     ConsoleColor::Color::Cyan);
    ConsoleColor::Print("==================================\n\n",   ConsoleColor::Color::Gray);

    // Check Character Availability
    if (characters.empty())
    {
        ConsoleColor::Print("No characters have been created.\n",   ConsoleColor::Color::Yellow);
        return;
    }

    // Display Stored Characters
    for (std::size_t i = 0; i < characters.size(); i++)
    {
        const Character& character = characters[i];

        std::cout << i + 1 << ". " << character.GetName() << " - ";

        if (character.GetCharacterClass() == CharacterClass::None)
        {
            ConsoleColor::Print("No Class", ConsoleColor::Color::Gray);
        }
        else
        {
            std::cout << character.GetCharacterClassName() << " Class";
        }
        std::ostringstream winRate;
        winRate << std::fixed << std::setprecision(2) << character.GetWinRate();
        std::cout << " | Level: " << character.GetLevel();
        std::cout << " | ";
        ConsoleColor::Print("Wins: " + std::to_string(character.GetWins()), ConsoleColor::Color::Green);
        std::cout << " | ";
        ConsoleColor::Print("Losses: " + std::to_string(character.GetLosses()), ConsoleColor::Color::Red);
        std::cout << " | Win Rate: " << winRate.str() << "%\n";
    }

    // Display Character Count
    std::cout << "\nTotal Characters: " << characters.size() << "\n";
}

// Displays the selected character's information, progression, resources, and attributes.
void ConsoleUI::DisplayCharacterStats(const Character& character) const
{
    // Retrieve Character Stats
    const CharacterStats& stats = character.GetStats();

    // Display Character Information
    ConsoleColor::Print("===== CHARACTER STATS =====\n\n", ConsoleColor::Color::Cyan);
    std::cout << "Name: " << character.GetName() << "\n";
    std::cout << "Class: " << character.GetCharacterClassName() << "\n";
    std::cout << "Level: " << character.GetLevel() << "\n\n";

    // Display Combat Record
    ConsoleColor::Print("===== COMBAT RECORD =====\n", ConsoleColor::Color::Cyan);
    ConsoleColor::Print("Wins: " + std::to_string(character.GetWins()) + "\n", ConsoleColor::Color::Green);
    ConsoleColor::Print("Losses: " + std::to_string(character.GetLosses()) + "\n", ConsoleColor::Color::Red);
    std::cout << "Total Battles: " << character.GetTotalBattles() << "\n";

    std::ostringstream winRate;
    winRate << std::fixed << std::setprecision(2) << character.GetWinRate();

    std::cout << "Win Rate: " << winRate.str() << "%\n\n";

    // Display Resources
    ConsoleColor::Print("===== RESOURCES =====\n", ConsoleColor::Color::Cyan);

    ConsoleColor::Print("Health: ", ConsoleColor::Color::Red);      // Health
    std::cout << stats.GetHealth().GetCurrentValue() << " / " << stats.GetHealth().GetMaxValue() << "\n";
    DisplayResourceBar(stats.GetHealth(), ConsoleColor::Color::Red);
    std::cout << "\nRegeneration Rate: " << stats.GetHealth().GetRegenRate() << "\n\n";
    
    ConsoleColor::Print("Stamina: ", ConsoleColor::Color::Green);   // Stamina
    std::cout << stats.GetStamina().GetCurrentValue() << " / " << stats.GetStamina().GetMaxValue() << "\n";
    DisplayResourceBar(stats.GetStamina(), ConsoleColor::Color::Green);
    std::cout << "\nRegeneration Rate: " << stats.GetStamina().GetRegenRate() << "\n\n";
    
    ConsoleColor::Print("Mana: ", ConsoleColor::Color::Blue);       // Mana
    std::cout << stats.GetMana().GetCurrentValue() << " / " << stats.GetMana().GetMaxValue() << "\n";
    DisplayResourceBar(stats.GetMana(), ConsoleColor::Color::Blue);
    std::cout << "\nRegeneration Rate: " << stats.GetMana().GetRegenRate() << "\n\n";

    // Display Attributes
    ConsoleColor::Print("===== ATTRIBUTES =====\n", ConsoleColor::Color::Cyan);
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
    ConsoleColor::Print("===== EDIT CHARACTER NAME =====\n\n", ConsoleColor::Color::Cyan);
    std::cout << "Current Name: " << character.GetName() << "\n";
}

//============================================================================================================================================================
//=============================== RESOURCE MENUS =============================================================================================================
//============================================================================================================================================================

// Displays the available resource stat editing options.
void ConsoleUI::DisplayResourceStatsEditMenu() const
{
    ConsoleColor::Print("==================================\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print("       EDIT RESOURCE STATS\n", ConsoleColor::Color::Cyan);
    ConsoleColor::Print("==================================\n\n", ConsoleColor::Color::Gray);

    ConsoleColor::Print("1. Edit Health\n", ConsoleColor::Color::Red);
    ConsoleColor::Print("2. Edit Stamina\n", ConsoleColor::Color::Green);
    ConsoleColor::Print("3. Edit Mana\n", ConsoleColor::Color::Blue);
    ConsoleColor::Print("0. Return to Edit Character\n\n", ConsoleColor::Color::Gray);

    ConsoleColor::Print("==================================\n", ConsoleColor::Color::Gray);
}

// Displays the selected resource's statistics and available editing options.
void ConsoleUI::DisplayResourceStatEditMenu(const Resource& resource, const std::string& resourceName) const
{
    // Display Resource Information
    ConsoleColor::Print("===== EDIT " + resourceName + " =====\n\n", ConsoleColor::Color::Cyan);
    std::cout << "Current Value: " << resource.GetCurrentValue() << "\n";
    std::cout << "Maximum Value: " << resource.GetMaxValue() << "\n";
    std::cout << "Regeneration Rate: " << resource.GetRegenRate() << "\n";

    DisplayResourceBar(resource, GetResourceColor(resourceName));
    std::cout << "\n\n";

    // Display Menu Options
    std::cout << "1. Edit Maximum Value\n";
    std::cout << "2. Edit Regeneration Rate\n";
    ConsoleColor::Print("0. Return to Resource Stats\n\n", ConsoleColor::Color::Gray);
}

// Displays the available resource management options.
void ConsoleUI::DisplayResourceManagementMenu() const
{
    ConsoleColor::Print("==================================\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print("         MODIFY RESOURCES\n", ConsoleColor::Color::Cyan);
    ConsoleColor::Print("==================================\n\n", ConsoleColor::Color::Gray);

    ConsoleColor::Print("1. Modify Health\n", ConsoleColor::Color::Red);
    ConsoleColor::Print("2. Modify Stamina\n", ConsoleColor::Color::Green);
    ConsoleColor::Print("3. Modify Mana\n", ConsoleColor::Color::Blue);
    std::cout << "4. Regenerate All Resources\n";
    std::cout << "5. Restore All Resources\n";
    ConsoleColor::Print("0. Return to Character Menu\n\n", ConsoleColor::Color::Gray);

    ConsoleColor::Print("==================================\n", ConsoleColor::Color::Gray);
}

// Displays the selected resource and available modification options.
void ConsoleUI::DisplayResourceModificationMenu(const Resource& resource, const std::string& resourceName) const
{
    // Display Resource Information
    ConsoleColor::Print("===== MODIFY " + resourceName + " =====\n\n", ConsoleColor::Color::Cyan);
    std::cout << "Current Value: " << resource.GetCurrentValue() << "\n";
    std::cout << "Maximum Value: " << resource.GetMaxValue() << "\n";
    std::cout << "Regeneration Rate: " << resource.GetRegenRate() << "\n";

    DisplayResourceBar(resource, GetResourceColor(resourceName));
    std::cout << "\n\n";

    // Display Menu Options
    std::cout << "1. Add " << resourceName << "\n";
    std::cout << "2. Remove " << resourceName << "\n";
    std::cout << "3. Regenerate " << resourceName << "\n";
    std::cout << "4. Fully Restore " << resourceName << "\n";
    ConsoleColor::Print("0. Return to Modify Resources\n\n", ConsoleColor::Color::Gray);
}

//============================================================================================================================================================
//============================== ATTRIBUTE MENUS =============================================================================================================
//============================================================================================================================================================

// Displays the available attribute editing options.
void ConsoleUI::DisplayAttributeEditMenu() const
{
    ConsoleColor::Print("==================================\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print("         EDIT ATTRIBUTES\n", ConsoleColor::Color::Cyan);
    ConsoleColor::Print("==================================\n\n", ConsoleColor::Color::Gray);

    std::cout << "1. Edit Strength\n";
    std::cout << "2. Edit Dexterity\n";
    std::cout << "3. Edit Intelligence\n";
    std::cout << "4. Edit Vitality\n";
    std::cout << "5. Edit Endurance\n";
    std::cout << "6. Edit Wisdom\n";
    ConsoleColor::Print("0. Return to Edit Character\n\n", ConsoleColor::Color::Gray);

    ConsoleColor::Print("==================================\n", ConsoleColor::Color::Gray);
}

// Displays the selected character attribute and its current value.
void ConsoleUI::DisplayAttributeEdit(const Character& character, const std::string& attributeName, float currentValue) const
{
    ConsoleColor::Print("===== EDIT ATTRIBUTE =====\n\n", ConsoleColor::Color::Cyan);
    std::cout << "Character: " << character.GetName() << "\n";
    std::cout << "Attribute: " << attributeName << "\n";
    std::cout << "Current Value: " << currentValue << "\n\n";
}

//============================================================================================================================================================
//================================ COMBAT MENUS ==============================================================================================================
//============================================================================================================================================================

// Displays the available combat simulation options and progression rules.
void ConsoleUI::DisplayCombatSimulationMenu() const
{
    ConsoleColor::Print("==================================\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print("        COMBAT SIMULATION\n", ConsoleColor::Color::Cyan);
    ConsoleColor::Print("==================================\n\n", ConsoleColor::Color::Gray);

    // Display Progression Rules
    ConsoleColor::Print("COMBAT PROGRESSION\n\n", ConsoleColor::Color::Cyan);

    ConsoleColor::Print("Victory:\n", ConsoleColor::Color::Green);
    std::cout << "- Gain one level and increased character stats.\n";
    std::cout << "- Fully restore stamina and mana.\n";
    std::cout << "- Recover up to 25% of maximum health.\n\n";

    ConsoleColor::Print("Defeat:\n", ConsoleColor::Color::Red);
    std::cout << "- Lose one level and associated stat bonuses.\n";
    std::cout << "- Character level cannot fall below one.\n";
    std::cout << "- Fully restore all resources.\n\n";

    ConsoleColor::Print("Manually ending combat does not affect progression.\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print("Random opponents do not receive progression changes.\n\n", ConsoleColor::Color::Gray);

    ConsoleColor::Print("==================================\n\n", ConsoleColor::Color::Gray);

    // Display Menu Options
    std::cout << "1. Character vs. Character (2 Player)\n";
    std::cout << "2. Character vs. Character (AI)\n";
    std::cout << "3. Character vs. Random Opponent (AI)\n";
    ConsoleColor::Print("0. Return to Main Menu\n\n", ConsoleColor::Color::Gray);

    ConsoleColor::Print("==================================\n", ConsoleColor::Color::Gray);
}

// Displays the available actions, resource costs, and availability during a combat turn.
void ConsoleUI::DisplayCombatActionMenu(const Character& character) const
{
    std::cout << "\n";

    // Display Physical Attack
    ConsoleColor::Print("1. Physical Attack ", ConsoleColor::Color::Red);
    std::cout << "(" << CombatSystem::GetPhysicalAttackCost() << " Stamina)";

    if (!CombatSystem::CanPerformPhysicalAttack(character))
    {
        ConsoleColor::Print(" [Insufficient Stamina]", ConsoleColor::Color::Yellow);
    }

    std::cout << "\n";

    // Display Magical Attack
    ConsoleColor::Print("2. Magical Attack  ", ConsoleColor::Color::Purple);
    std::cout << "(" << CombatSystem::GetMagicalAttackCost() << " Mana)";

    if (!CombatSystem::CanPerformMagicalAttack(character))
    {
        ConsoleColor::Print(" [Insufficient Mana]", ConsoleColor::Color::Yellow);
    }

    std::cout << "\n";

    // Display Healing
    ConsoleColor::Print("3. Heal            ", ConsoleColor::Color::Green);
    std::cout << "(" << CombatSystem::GetHealingCost() << " Mana)";

    if (!CombatSystem::CanPerformHealing(character))
    {
        ConsoleColor::Print(" [Insufficient Mana]", ConsoleColor::Color::Yellow);
    }

    std::cout << "\n";

    // Display Remaining Combat Actions
    std::cout << "4. Pass Turn\n";
    ConsoleColor::Print("0. End Combat Simulation\n\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print(std::string(70, '=') + "\n", ConsoleColor::Color::Gray);
}

//============================================================================================================================================================
//=============================== COMBAT DISPLAY =============================================================================================================
//============================================================================================================================================================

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
    auto displayRow = [columnWidth](const std::string& left, const std::string& right, ConsoleColor::Color color = ConsoleColor::Color::White)
        {
            std::ostringstream output;

            output << std::left << std::setw(columnWidth) << left.substr(0, columnWidth - 1);
            output << std::right << std::setw(columnWidth) << right.substr(0, columnWidth - 1);
            output << "\n";

            ConsoleColor::Print(output.str(), color);
        };

    // Combat Header
    ConsoleColor::Print(std::string(70, '=') + "\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print("                          COMBAT SIMULATION\n", ConsoleColor::Color::Cyan);
    ConsoleColor::Print(std::string(70, '=') + "\n\n", ConsoleColor::Color::Gray);

    // Character Information
    displayRow(firstCharacter.GetName(), secondCharacter.GetName(), ConsoleColor::Color::Cyan);
    displayRow("Class: " + firstCharacter.GetCharacterClassName(), "Class: " + secondCharacter.GetCharacterClassName());
    displayRow("Level: " + std::to_string(firstCharacter.GetLevel()), "Level: " + std::to_string(secondCharacter.GetLevel()));

    ConsoleColor::Print(std::string(70, '-') + "\n\n", ConsoleColor::Color::Gray);

    // Display Health
    displayRow("Health: " + formatResource(firstStats.GetHealth()), "Health: " + formatResource(secondStats.GetHealth()), ConsoleColor::Color::Red);

    DisplayResourceBar(firstStats.GetHealth(), ConsoleColor::Color::Red);
    std::cout << std::string(columnWidth * 2 - 2 * (resourceBarWidth_ + 2), ' ');
    DisplayResourceBar(secondStats.GetHealth(), ConsoleColor::Color::Red);
    std::cout << "\n";

    // Display Stamina
    displayRow("Stamina: " + formatResource(firstStats.GetStamina()), "Stamina: " + formatResource(secondStats.GetStamina()), ConsoleColor::Color::Green);

    DisplayResourceBar(firstStats.GetStamina(), ConsoleColor::Color::Green);
    std::cout << std::string(columnWidth * 2 - 2 * (resourceBarWidth_ + 2), ' ');
    DisplayResourceBar(secondStats.GetStamina(), ConsoleColor::Color::Green);
    std::cout << "\n";

    // Display Mana
    displayRow("Mana: " + formatResource(firstStats.GetMana()), "Mana: " + formatResource(secondStats.GetMana()), ConsoleColor::Color::Blue);

    DisplayResourceBar(firstStats.GetMana(), ConsoleColor::Color::Blue);
    std::cout << std::string(columnWidth * 2 - 2 * (resourceBarWidth_ + 2), ' ');
    DisplayResourceBar(secondStats.GetMana(), ConsoleColor::Color::Blue);
    std::cout << "\n\n";

    // Display Attributes
    displayRow("Strength: " + formatAttribute(firstStats.GetStrength()), "Strength: " + formatAttribute(secondStats.GetStrength()));
    displayRow("Dexterity: " + formatAttribute(firstStats.GetDexterity()), "Dexterity: " + formatAttribute(secondStats.GetDexterity()));
    displayRow("Intelligence: " + formatAttribute(firstStats.GetIntelligence()), "Intelligence: " + formatAttribute(secondStats.GetIntelligence()));
    displayRow("Vitality: " + formatAttribute(firstStats.GetVitality()), "Vitality: " + formatAttribute(secondStats.GetVitality()));
    displayRow("Endurance: " + formatAttribute(firstStats.GetEndurance()), "Endurance: " + formatAttribute(secondStats.GetEndurance()));
    displayRow("Wisdom: " + formatAttribute(firstStats.GetWisdom()), "Wisdom: " + formatAttribute(secondStats.GetWisdom()));

    ConsoleColor::Print("\n" + std::string(70, '=') + "\n", ConsoleColor::Color::Gray);

    // Reset Console Alignment
    std::cout << std::left;
}

// Displays the current combat round and active character.
void ConsoleUI::DisplayCombatTurn(int round, const Character& currentCharacter) const
{
    ConsoleColor::Print("Round: ", ConsoleColor::Color::Cyan);
    std::cout << round << "\n";

    ConsoleColor::Print("Current Turn: " + currentCharacter.GetName() + "\n", ConsoleColor::Color::Cyan);
    ConsoleColor::Print(std::string(70, '-') + "\n", ConsoleColor::Color::Gray);
}

// Displays the most recent combat action performed by each participant.
void ConsoleUI::DisplayCombatActions(const std::string& firstCharacterAction, const std::string& secondCharacterAction) const
{
    ConsoleColor::Print("RECENT COMBAT ACTIONS\n\n", ConsoleColor::Color::Cyan);

    // Display Colored Combat Actions
    auto displayAction = [](const std::string& action)
        {
            ConsoleColor::Color color = ConsoleColor::Color::White;

            if (action.find("physical damage") != std::string::npos)
            {
                color = ConsoleColor::Color::Red;
            }
            else if (action.find("magical damage") != std::string::npos)
            {
                color = ConsoleColor::Color::Purple;
            }
            else if (action.find("restored") != std::string::npos)
            {
                color = ConsoleColor::Color::Green;
            }
            else if (action.find("passed their turn") != std::string::npos || action.find("No action performed") != std::string::npos)
            {
                color = ConsoleColor::Color::Gray;
            }

            ConsoleColor::Print(action + "\n", color);
        };

    displayAction(firstCharacterAction);
    displayAction(secondCharacterAction);

    ConsoleColor::Print(std::string(70, '=') + "\n", ConsoleColor::Color::Gray);
}

// Displays the winner, defeated character, or manual combat termination.
void ConsoleUI::DisplayCombatOutcome(const Character& firstCharacter, const Character& secondCharacter) const
{
    ConsoleColor::Print("COMBAT OUTCOME\n", ConsoleColor::Color::Cyan);
    ConsoleColor::Print(std::string(70, '-') + "\n", ConsoleColor::Color::Gray);

    // Display Combat Result
    if (firstCharacter.IsDefeated() && secondCharacter.IsDefeated())
    {
        ConsoleColor::Print("Both characters have been defeated.\n", ConsoleColor::Color::Yellow);
        std::cout << "No winner was determined.\n";
    }
    else if (firstCharacter.IsDefeated())
    {
        ConsoleColor::Print("Winner: " + secondCharacter.GetName() + "\n", ConsoleColor::Color::Green);
        ConsoleColor::Print("Defeated: " + firstCharacter.GetName() + "\n", ConsoleColor::Color::Red);
    }
    else if (secondCharacter.IsDefeated())
    {
        ConsoleColor::Print("Winner: " + firstCharacter.GetName() + "\n", ConsoleColor::Color::Green);
        ConsoleColor::Print("Defeated: " + secondCharacter.GetName() + "\n", ConsoleColor::Color::Red);
    }
    else
    {
        ConsoleColor::Print("Combat simulation ended manually.\n", ConsoleColor::Color::Yellow);
        std::cout << "No winner was determined.\n";
    }

    ConsoleColor::Print(std::string(70, '=') + "\n", ConsoleColor::Color::Gray);
}

//============================================================================================================================================================
//============================= PROGRESSION DISPLAY ==========================================================================================================
//============================================================================================================================================================

// Displays a death message when a player-controlled character is defeated.
void ConsoleUI::DisplayPlayerDeath(const Character& character) const
{
    ConsoleColor::Print("\n" + std::string(70, '=') + "\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print("                               YOU DIED\n", ConsoleColor::Color::Red);
    ConsoleColor::Print(std::string(70, '=') + "\n\n", ConsoleColor::Color::Gray);

    ConsoleColor::Print(character.GetName() + " has been defeated.\n", ConsoleColor::Color::Red);
}

// Displays character progression changes and post-combat resource recovery.
void ConsoleUI::DisplayCharacterProgression(const Character& previousCharacter, const Character& character) const
{
    // Retrieve Character Stats
    const CharacterStats& previousStats = previousCharacter.GetStats();
    const CharacterStats& stats = character.GetStats();

    // Determine Progression Changes
    bool hasLeveledUp = character.GetLevel() > previousCharacter.GetLevel();
    bool hasLeveledDown = character.GetLevel() < previousCharacter.GetLevel();
    bool hasWon = character.GetWins() > previousCharacter.GetWins();

    // Display Progression Header
    ConsoleColor::Print("\n" + std::string(70, '=') + "\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print("CHARACTER PROGRESSION: " + character.GetName() + "\n", ConsoleColor::Color::Cyan);
    ConsoleColor::Print(std::string(70, '-') + "\n", ConsoleColor::Color::Gray);

    // Display Level Changes
    if (hasLeveledUp)
    {
        ConsoleColor::Print("LEVEL UP!\n", ConsoleColor::Color::Green);
    }
    else if (hasLeveledDown)
    {
        ConsoleColor::Print("LEVEL DOWN!\n", ConsoleColor::Color::Red);
    }
    else
    {
        ConsoleColor::Print("Minimum character level reached.\n", ConsoleColor::Color::Yellow);
    }

    // Format and Display Stat Changes
    auto displayChange = [](const std::string& statName, float previousValue, float currentValue, bool isLossCounter = false)
        {
            float difference = currentValue - previousValue;

            std::ostringstream output;
            output << std::left << std::setw(20) << statName;
            output << std::setw(8) << previousValue << " -> ";
            output << std::setw(8) << currentValue;

            if (difference > 0.0f)
            {
                output << "(+" << difference << ")\n";

                ConsoleColor::Color color = isLossCounter ? ConsoleColor::Color::Red : ConsoleColor::Color::Green;
                ConsoleColor::Print(output.str(), color);
            }
            else if (difference < 0.0f)
            {
                output << "(" << difference << ")\n";
                ConsoleColor::Print(output.str(), ConsoleColor::Color::Red);
            }
            else
            {
                output << "(No Change)\n";
                ConsoleColor::Print(output.str(), ConsoleColor::Color::Gray);
            }
        };

    // Display Combat Record Changes
    std::cout << "\n";
    displayChange("Level:", static_cast<float>(previousCharacter.GetLevel()), static_cast<float>(character.GetLevel()));
    displayChange("Wins:", static_cast<float>(previousCharacter.GetWins()), static_cast<float>(character.GetWins()));
    displayChange("Losses:", static_cast<float>(previousCharacter.GetLosses()), static_cast<float>(character.GetLosses()), true);

    // Display Maximum Resource Changes
    ConsoleColor::Print("\nRESOURCE CHANGES\n", ConsoleColor::Color::Cyan);

    displayChange("Maximum Health:", previousStats.GetHealth().GetMaxValue(), stats.GetHealth().GetMaxValue());
    displayChange("Maximum Stamina:", previousStats.GetStamina().GetMaxValue(), stats.GetStamina().GetMaxValue());
    displayChange("Maximum Mana:", previousStats.GetMana().GetMaxValue(), stats.GetMana().GetMaxValue());

    // Display Attribute Changes
    ConsoleColor::Print("\nATTRIBUTE CHANGES\n", ConsoleColor::Color::Cyan);

    displayChange("Strength:", previousStats.GetStrength(), stats.GetStrength());
    displayChange("Dexterity:", previousStats.GetDexterity(), stats.GetDexterity());
    displayChange("Intelligence:", previousStats.GetIntelligence(), stats.GetIntelligence());
    displayChange("Vitality:", previousStats.GetVitality(), stats.GetVitality());
    displayChange("Endurance:", previousStats.GetEndurance(), stats.GetEndurance());
    displayChange("Wisdom:", previousStats.GetWisdom(), stats.GetWisdom());

    // Display Resource Recovery
    ConsoleColor::Print("\nRESOURCE RECOVERY\n", ConsoleColor::Color::Cyan);

    ConsoleColor::Print("Health: ", ConsoleColor::Color::Red);
    std::cout << stats.GetHealth().GetCurrentValue() << " / " << stats.GetHealth().GetMaxValue() << "\n";
    DisplayResourceBar(stats.GetHealth(), ConsoleColor::Color::Red);
    std::cout << "\n";

    ConsoleColor::Print("Stamina: ", ConsoleColor::Color::Green);
    std::cout << stats.GetStamina().GetCurrentValue() << " / " << stats.GetStamina().GetMaxValue() << "\n";
    DisplayResourceBar(stats.GetStamina(), ConsoleColor::Color::Green);
    std::cout << "\n";

    ConsoleColor::Print("Mana: ", ConsoleColor::Color::Blue);
    std::cout << stats.GetMana().GetCurrentValue() << " / " << stats.GetMana().GetMaxValue() << "\n";
    DisplayResourceBar(stats.GetMana(), ConsoleColor::Color::Blue);
    std::cout << "\n\n";

    // Display Recovery Result
    if (hasWon)
    {
        ConsoleColor::Print("Stamina and mana have been fully restored.\n", ConsoleColor::Color::Green);
        ConsoleColor::Print("Health recovery of up to 25% of maximum health applied.\n", ConsoleColor::Color::Green);
    }
    else
    {
        ConsoleColor::Print("All character resources have been restored.\n", ConsoleColor::Color::Green);
    }

    ConsoleColor::Print(std::string(70, '=') + "\n", ConsoleColor::Color::Gray);
}

//============================================================================================================================================================
//=========================== RESOURCE PROGRESS BARS =========================================================================================================
//============================================================================================================================================================

// Displays a colored progress bar representing the current resource value.
void ConsoleUI::DisplayResourceBar(const Resource& resource, ConsoleColor::Color color) const
{
    // Calculate Resource Ratio
    float ratio = 0.0f;

    if (resource.GetMaxValue() > 0.0f)
    {
        ratio = resource.GetCurrentValue() / resource.GetMaxValue();
    }

    // Calculate Progress Bar Segments
    ratio = std::clamp(ratio, 0.0f, 1.0f);

    int filledSegments = static_cast<int>(std::round(ratio * resourceBarWidth_));
    int emptySegments = resourceBarWidth_ - filledSegments;

    // Display Progress Bar
    ConsoleColor::Print("[", ConsoleColor::Color::Gray);
    ConsoleColor::Print(std::string(filledSegments, '#'), color);
    ConsoleColor::Print(std::string(emptySegments, '-'), ConsoleColor::Color::Gray);
    ConsoleColor::Print("]", ConsoleColor::Color::Gray);
}

// Returns the display color associated with the selected resource.
ConsoleColor::Color ConsoleUI::GetResourceColor(const std::string& resourceName) const
{
    if (resourceName == "Health")
    {
        return ConsoleColor::Color::Red;
    }
    else if (resourceName == "Stamina")
    {
        return ConsoleColor::Color::Green;
    }
    else if (resourceName == "Mana")
    {
        return ConsoleColor::Color::Blue;
    }

    return ConsoleColor::Color::White;
}