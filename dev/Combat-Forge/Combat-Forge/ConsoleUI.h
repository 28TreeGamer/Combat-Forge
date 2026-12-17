#pragma once

#include <string>
#include <vector>

#include "Character.h"
#include "ConsoleColor.h"
#include "Resource.h"

// Manages the visual presentation of the program.
// Displays menus, character information, resource bars, and combat results.
// Uses ConsoleColor to format console text.

class ConsoleUI
{
public:
    // Main Menu
    void DisplayMainMenu() const;

    // Character Menus
    void DisplayCharacterClassMenu() const;
    void DisplayCharacterMenu() const;
    void DisplayCharacterEditMenu() const;

    // Character Display
    void DisplayCharacterList(const std::vector<Character>& characters) const;
    void DisplayCharacterStats(const Character& character) const;
    void DisplayCharacterNameEdit(const Character& character) const;

    // Resource Menus
    void DisplayResourceStatsEditMenu() const;
    void DisplayResourceStatEditMenu(const Resource& resource, const std::string& resourceName) const;
    void DisplayResourceManagementMenu() const;
    void DisplayResourceModificationMenu(const Resource& resource, const std::string& resourceName) const;

    // Attribute Menus
    void DisplayAttributeEditMenu() const;
    void DisplayAttributeEdit(const Character& character, const std::string& attributeName, float currentValue) const;

    // Combat Menus
    void DisplayCombatSimulationMenu() const;
    void DisplayCombatActionMenu(const Character& character) const;

    // Combat Display
    void DisplayCombatStatus(const Character& firstCharacter, const Character& secondCharacter) const;
    void DisplayCombatTurn(int round, const Character& currentCharacter) const;
    void DisplayCombatActions(const std::string& firstCharacterAction, const std::string& secondCharacterAction) const;
    void DisplayCombatOutcome(const Character& firstCharacter, const Character& secondCharacter) const;
    void DisplayPlayerDeath(const Character& character) const;
    void DisplayCharacterProgression(const Character& previousCharacter, const Character& character) const;

private:
    // Resource Display
    void DisplayResource(const Resource& resource, const std::string& resourceName, bool showRegenRate = false) const;
    void DisplayResourceInformation(const Resource& resource, const std::string& resourceName) const;

    // Resource Progress Bars
    void DisplayResourceBar(const Resource& resource, ConsoleColor::Color color) const;
    ConsoleColor::Color GetResourceColor(const std::string& resourceName) const;

    // Fields
    static constexpr int resourceBarWidth_ = 20;
};