#pragma once

#include <string>
#include <vector>
#include "Character.h"
#include "EnumLibrary.h"

// Runs large-scale combat simulations to evaluate character class balance.
// Uses CharacterTemplate, CombatSystem, and CombatAI to simulate battles.
// Tracks and displays combat outcomes, actions, damage, healing, and resource usage.

class MassSimulation
{
public:
    void RunSimulation() const;

private:
    // Simulation Results
    struct SimulationResults
    {
        int battles = 0;
        int firstWins = 0;
        int secondWins = 0;
        int draws = 0;
        int rounds = 0;
        int completedRounds = 0;
        int turns = 0;

        int physicalAttacks = 0;
        int magicalAttacks = 0;
        int healingActions = 0;
        int passedTurns = 0;

        int staminaDepletions = 0;
        int manaDepletions = 0;

        float totalDamage = 0.0f;
        float totalHealing = 0.0f;
        float staminaConsumed = 0.0f;
        float manaConsumed = 0.0f;
        float healthRegenerated = 0.0f;
        float staminaRegenerated = 0.0f;
        float manaRegenerated = 0.0f;
    };

    // Matchup Results
    struct MatchupResults
    {
        std::string firstName;
        std::string secondName;
        SimulationResults results;
    };

    // Combat Simulation
    SimulationResults SimulateMatchup(CharacterClass firstClass, CharacterClass secondClass) const;
    void SimulateBattle(CharacterClass firstClass, CharacterClass secondClass, bool firstStarts, SimulationResults& results) const;
    void SimulateTurn(Character& attacker, Character& target, SimulationResults& results) const;
    void ExecuteAction(Character& attacker, Character& target, CombatAction action, SimulationResults& results) const;
    void RegenerateResources(Character& character, SimulationResults& results) const;

    // Simulation Reporting
    void DisplayResults(const SimulationResults& results, const std::string& firstName, const std::string& secondName, int matchupNumber, int totalMatchups) const;
    void DisplaySummary(const std::vector<MatchupResults>& matchups) const;
    void DisplayWinRate(const std::string& name, int wins, int battles) const;
    void DisplayCentered(const std::string& text) const;

    // Simulation Utilities
    float CalculatePercentage(int value, int total) const;
    std::string GetCharacterClassName(CharacterClass characterClass) const;

    // Fields
    static constexpr int battlesPerMatchup_ = 100000;
    static constexpr int maximumRounds_ = 10;
    static constexpr int simulationLevel_ = 1;      // NOT BALANCED BEYOND LEVEL 1. WARRIOR WILL WIN ALMOST ALWAYS 
    static constexpr int displayWidth_ = 70;
    static constexpr int barWidth_ = 20;
};