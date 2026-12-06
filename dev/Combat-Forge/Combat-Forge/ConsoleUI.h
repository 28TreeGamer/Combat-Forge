#pragma once

#include "Character.h"

class ConsoleUI
{
public:
    // Main Menu
    void DisplayMainMenu() const;
    // Character Menus
    void DisplayCharacterClassMenu() const;
    void DisplayCharacterMenu() const;
    void DisplayCharacterEditMenu() const;
    // Resource Menus
    void DisplayResourceStatsEditMenu() const;
    void DisplayResourceManagementMenu() const;
    // Attribute Menu
    void DisplayAttributeEditMenu() const;
    // Combat Menus
    void DisplayCombatSimulationMenu() const;
    void DisplayCombatActionMenu() const;
    // Combat Display
    void DisplayCombatStatus(const Character& firstCharacter, const Character& secondCharacter) const;
};