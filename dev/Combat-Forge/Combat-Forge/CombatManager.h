#pragma once

#include <string>
#include "Character.h"
#include "ConsoleUI.h"
#include "CharacterManager.h"

// Declares the CombatManager class, its functions, and fields.
// The CombatManager class is responsible for managing combat simulations within the application. 
// This includes selecting combat participants, starting combat, managing character turns and rounds, executing combat actions, and displaying combat outcomes.
// The class accesses stored characters through CharacterManager Classes and uses CharacterTemplate Classes to generate temporary opponents.
// The class uses CombatSystem Classes to calculate and apply damage and healing. It also uses CombatAI Classes to determine which combat actions automated opponents perform.
// The class uses ConsoleUI Classes to display menus and combat status, and Utilities to receive and validate user input.
// This class does not maintain its own collection of stored characters or perform its own damage and healing calculations.
// Its main purpose is to connect the systems needed for combat and manage the flow of combat simulations separately from application and character management.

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
    void RunCombatSimulation(Character& firstCharacter, Character& secondCharacter, bool isSecondCharacterAI = false);

    // Combat Actions
    std::string PerformPhysicalAttack(Character& attacker, Character& target);
    std::string PerformMagicalAttack(Character& attacker, Character& target);
    std::string PerformHealing(Character& healer);

    // Combat Outcome
    void DisplayCombatOutcome(const Character& firstCharacter, const Character& secondCharacter, const std::string& lastCombatAction) const;

    // Fields
    ConsoleUI& consoleUI_;
    CharacterManager& characterManager_;
};