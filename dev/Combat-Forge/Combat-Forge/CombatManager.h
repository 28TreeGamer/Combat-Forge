#pragma once

#include <string>
#include "ConsoleUI.h"
#include "CharacterManager.h"
#include "Character.h"

// Manages combat simulations between characters.
// Controls participant selection, turn order, combat actions, and character progression.
// Works with CharacterManager, CombatSystem, CombatAI, and ConsoleUI to run combat.

class CombatManager
{
public:
    // Constructor
    CombatManager(ConsoleUI& consoleUI, CharacterManager& characterManager);

    // Combat Management
    void CombatSimulationMenu();

private:
    // Combat Management
    void StartCharacterCombat(bool isSecondCharacterAI = false);
    void StartRandomCombat();
    Character* SelectCombatParticipant(const Character* excludedCharacter = nullptr) const;

    // Combat Simulation
    void RunCombatSimulation(Character& firstCharacter, Character& secondCharacter, bool isSecondCharacterAI = false, bool isRandomOpponent = false);
    void ProcessCombatOutcome(Character& firstCharacter, Character& secondCharacter, bool isSecondCharacterAI, bool isRandomOpponent);

    // Combat Actions
    std::string PerformPhysicalAttack(Character& attacker, Character& target);
    std::string PerformMagicalAttack(Character& attacker, Character& target);
    std::string PerformHealing(Character& healer);

    // Fields
    ConsoleUI& consoleUI_;
    CharacterManager& characterManager_;
};