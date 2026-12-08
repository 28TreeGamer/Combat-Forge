#pragma once

#include <string>
#include <vector>
#include "Character.h"
#include "Resource.h"

// Declares the ConsoleUI class and its functions.
// The ConsoleUI class is responsible for displaying menus, character information, resource values, attributes, and combat information.
// The class receives information from CharacterManager Class, CharacterEditor Class, and CombatManager Class without modifying the original characters.
// The class displays character editing menus, resource management menus, combat status, current turns, recent combat actions, and final combat outcomes.
// This class does not store characters, modify character statistics, validate user input, or control combat simulations.
// Its main purpose is to keep the application's visual presentation separate from its underlying functionality.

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
    void DisplayCombatActionMenu() const;

    // Combat Display
    void DisplayCombatStatus(const Character& firstCharacter, const Character& secondCharacter) const;
    void DisplayCombatTurn(int round, const Character& currentCharacter) const;
    void DisplayCombatActions(const std::string& firstCharacterAction, const std::string& secondCharacterAction) const;
    void DisplayCombatOutcome(const Character& firstCharacter, const Character& secondCharacter) const;
};