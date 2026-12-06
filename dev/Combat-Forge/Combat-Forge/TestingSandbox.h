#pragma once

#include <vector>
#include <string>
#include "Character.h"
#include "ConsoleUI.h"
#include "Resource.h"

class TestingSandbox
{
public:
    // Constructor
    TestingSandbox();

    // Program Flow
    void Run();

private:
    // Character Management
    void CreateCharacter();
    void SelectCharacterClass(Character& character);
    void ViewAllCharacters() const;
    void SelectCharacter();
    void RemoveCharacter();
    void CharacterMenu(Character& character);
    void ViewCharacterStats(const Character& character) const;

    // Character Editing
    void EditCharacter(Character& character);
    void EditCharacterName(Character& character);

    // Resource Stat Editing
    void EditResourceStats(Character& character);
    void EditResourceStat(Resource& resource, const std::string& resourceName);

    // Attribute Editing
    void EditCharacterAttributes(Character& character);
    void EditCharacterAttribute(Character& character, int selection);

    // Resource Management
    void ManageResources(Character& character);
    void ModifyResource(Resource& resource, const std::string& resourceName);

    // Combat Simulation
    void CombatSimulationMenu();
    void StartCharacterCombat(bool isSecondCharacterAI = false);
    void StartRandomCombat();
    int SelectCombatParticipant(int excludedIndex = -1) const;
    void RunCombatSimulation(Character& firstCharacter, Character& secondCharacter, bool isSecondCharacterAI = false);
    std::string PerformPhysicalAttack(Character& attacker, Character& target);
    std::string PerformMagicalAttack(Character& attacker, Character& target);
    std::string PerformHealing(Character& healer);
    void DisplayCombatOutcome(const Character& firstCharacter, const Character& secondCharacter, const std::string& lastCombatAction) const;

    // Member Variables
    ConsoleUI consoleUI_;
    std::vector<Character> characters_;
    bool isRunning_;
};