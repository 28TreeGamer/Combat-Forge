#include "MassSimulation.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <ios>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Character.h"
#include "CharacterStats.h"
#include "CharacterTemplate.h"
#include "CombatAI.h"
#include "CombatSystem.h"
#include "ConsoleColor.h"
#include "EnumLibrary.h"

// Runs large-scale combat simulations to evaluate character class balance.
// Uses CharacterTemplate, CombatSystem, and CombatAI to simulate battles.
// Tracks and displays combat outcomes, actions, damage, healing, and resource usage.

//============================================================================================================================================================
//=========================== SIMULATION MANAGEMENT ==========================================================================================================
//============================================================================================================================================================

// Executes all standard character class matchups.
void MassSimulation::RunSimulation() const
{
    const std::vector<CharacterClass> classes =
    {
        CharacterClass::Warrior,
        CharacterClass::Ranger,
        CharacterClass::Mage
    };

    int classCount = static_cast<int>(classes.size());
    int totalMatchups = classCount * (classCount + 1) / 2;
    int totalBattles = totalMatchups * battlesPerMatchup_;

    std::vector<MatchupResults> matchups;

    const std::string separator(displayWidth_, '=');

    ConsoleColor::Print(separator + "\n", ConsoleColor::Color::Gray);
    DisplayCentered("MASS COMBAT SIMULATION");
    ConsoleColor::Print(separator + "\n\n", ConsoleColor::Color::Gray);

    std::cout << std::left;
    std::cout << "  " << std::setw(23) << "Total Matchups:" << std::setw(10) << totalMatchups;
    std::cout << std::setw(25) << "Battles per Matchup:" << battlesPerMatchup_ << "\n";

    std::cout << "  " << std::setw(23) << "Total Battles:" << std::setw(10) << totalBattles;
    std::cout << std::setw(25) << "Maximum Rounds:" << maximumRounds_ << "\n";

    std::cout << "  " << std::setw(23) << "Character Level:" << simulationLevel_ << "\n\n";

    ConsoleColor::Print(separator + "\n\n", ConsoleColor::Color::Gray);

    // Execute Character Class Matchups
    for (int first = 0; first < classCount; first++)
    {
        for (int second = first; second < classCount; second++)
        {
            MatchupResults matchup;

            matchup.firstName = GetCharacterClassName(classes[first]);
            matchup.secondName = GetCharacterClassName(classes[second]);
            matchup.results = SimulateMatchup(classes[first], classes[second]);

            matchups.push_back(matchup);

            DisplayResults(matchup.results, matchup.firstName, matchup.secondName, static_cast<int>(matchups.size()), totalMatchups);
        }
    }

    DisplaySummary(matchups);
}

// Executes repeated battles between two character classes.
MassSimulation::SimulationResults MassSimulation::SimulateMatchup(CharacterClass firstClass, CharacterClass secondClass) const
{
    SimulationResults results;

    for (int i = 0; i < battlesPerMatchup_; i++)
    {
        bool firstStarts = i % 2 == 0;

        SimulateBattle(firstClass, secondClass, firstStarts, results);
    }

    return results;
}

//============================================================================================================================================================
//============================= COMBAT SIMULATION ============================================================================================================
//============================================================================================================================================================

// Executes a complete automated battle.
void MassSimulation::SimulateBattle(CharacterClass firstClass, CharacterClass secondClass, bool firstStarts, SimulationResults& results) const
{
    Character firstCharacter;
    Character secondCharacter;

    CharacterTemplate::ApplyTemplate(firstCharacter, firstClass);
    CharacterTemplate::ApplyTemplate(secondCharacter, secondClass);

    // Apply Simulation Level
    while (firstCharacter.GetLevel() < simulationLevel_)
    {
        firstCharacter.LevelUp();
        secondCharacter.LevelUp();
    }

    // Restore Starting Resources
    firstCharacter.GetStats().RestoreAllResources();
    secondCharacter.GetStats().RestoreAllResources();

    Character& attacker = firstStarts ? firstCharacter : secondCharacter;
    Character& responder = firstStarts ? secondCharacter : firstCharacter;

    int round = 0;

    results.battles++;

    // Execute Combat Rounds
    while (firstCharacter.IsAlive() && secondCharacter.IsAlive() && round < maximumRounds_)
    {
        round++;

        SimulateTurn(attacker, responder, results);

        if (responder.IsDefeated())
            break;

        SimulateTurn(responder, attacker, results);

        if (attacker.IsDefeated())
            break;

        RegenerateResources(firstCharacter, results);
        RegenerateResources(secondCharacter, results);

        results.completedRounds++;
    }

    results.rounds += round;

    // Record Combat Outcome
    if (firstCharacter.IsAlive() && secondCharacter.IsDefeated())
        results.firstWins++;
    else if (secondCharacter.IsAlive() && firstCharacter.IsDefeated())
        results.secondWins++;
    else
        results.draws++;
}

// Executes an automated combat turn and records resource usage.
void MassSimulation::SimulateTurn(Character& attacker, Character& target, SimulationResults& results) const
{
    CharacterStats& stats = attacker.GetStats();

    float previousStamina = stats.GetStamina().GetCurrentValue();
    float previousMana = stats.GetMana().GetCurrentValue();

    CombatAction action = CombatAI::SelectAction(attacker);

    ExecuteAction(attacker, target, action, results);

    results.turns++;

    // Record Resource Consumption
    results.staminaConsumed += previousStamina - stats.GetStamina().GetCurrentValue();
    results.manaConsumed += previousMana - stats.GetMana().GetCurrentValue();

    // Record Resource Depletion
    if (previousStamina > 0.0f && stats.GetStamina().IsEmpty())
        results.staminaDepletions++;

    if (previousMana > 0.0f && stats.GetMana().IsEmpty())
        results.manaDepletions++;
}

//============================================================================================================================================================
//=============================== COMBAT ACTIONS =============================================================================================================
//============================================================================================================================================================

// Executes the selected combat action and records its results.
void MassSimulation::ExecuteAction(Character& attacker, Character& target, CombatAction action, SimulationResults& results) const
{
    switch (action)
    {
    case CombatAction::PhysicalAttack:
    {
        if (!CombatSystem::ConsumePhysicalAttackCost(attacker))
            throw std::runtime_error("Simulation Error: Insufficient stamina for physical attack.");

        float damage = CombatSystem::CalculatePhysicalDamage(attacker);

        results.totalDamage += CombatSystem::ApplyDamage(target, damage);
        results.physicalAttacks++;

        break;
    }

    case CombatAction::MagicalAttack:
    {
        if (!CombatSystem::ConsumeMagicalAttackCost(attacker))
            throw std::runtime_error("Simulation Error: Insufficient mana for magical attack.");

        float damage = CombatSystem::CalculateMagicalDamage(attacker);

        results.totalDamage += CombatSystem::ApplyDamage(target, damage);
        results.magicalAttacks++;

        break;
    }

    case CombatAction::Heal:
    {
        if (!CombatSystem::ConsumeHealingCost(attacker))
            throw std::runtime_error("Simulation Error: Insufficient mana for healing.");

        float healing = CombatSystem::CalculateHealing(attacker);

        results.totalHealing += CombatSystem::ApplyHealing(attacker, healing);
        results.healingActions++;

        break;
    }

    case CombatAction::PassTurn:
        results.passedTurns++;
        break;

    default:
        throw std::runtime_error("Simulation Error: Invalid combat action.");
    }
}

// Regenerates character resources and records restored values.
void MassSimulation::RegenerateResources(Character& character, SimulationResults& results) const
{
    CharacterStats& stats = character.GetStats();

    float previousHealth = stats.GetHealth().GetCurrentValue();
    float previousStamina = stats.GetStamina().GetCurrentValue();
    float previousMana = stats.GetMana().GetCurrentValue();

    stats.RegenerateResources();

    results.healthRegenerated += stats.GetHealth().GetCurrentValue() - previousHealth;
    results.staminaRegenerated += stats.GetStamina().GetCurrentValue() - previousStamina;
    results.manaRegenerated += stats.GetMana().GetCurrentValue() - previousMana;
}

//============================================================================================================================================================
//============================ SIMULATION REPORTING ==========================================================================================================
//============================================================================================================================================================

// Displays the collected statistics for a character class matchup.
void MassSimulation::DisplayResults(const SimulationResults& results, const std::string& firstName, const std::string& secondName, int matchupNumber, int totalMatchups) const
{
    const std::string separator(displayWidth_, '=');
    const std::string divider(displayWidth_, '-');

    float battles = static_cast<float>(results.battles);

    float averageRounds = battles > 0.0f ? results.rounds / battles : 0.0f;
    float averageDamage = battles > 0.0f ? results.totalDamage / battles : 0.0f;
    float averageHealing = battles > 0.0f ? results.totalHealing / battles : 0.0f;

    std::cout << std::fixed << std::setprecision(2);

    // Matchup Header
    std::ostringstream matchupHeader;

    matchupHeader << "MATCHUP " << std::setfill('0') << std::setw(2) << matchupNumber;
    matchupHeader << " / " << std::setw(2) << totalMatchups;

    ConsoleColor::Print(separator + "\n", ConsoleColor::Color::Gray);
    DisplayCentered(matchupHeader.str());
    DisplayCentered(firstName + " VS. " + secondName);
    ConsoleColor::Print(separator + "\n\n", ConsoleColor::Color::Gray);

    // Combat Outcomes
    DisplayCentered("COMBAT OUTCOMES");

    std::cout << "\n";

    DisplayWinRate(firstName + " (1)", results.firstWins, results.battles);
    DisplayWinRate(secondName + " (2)", results.secondWins, results.battles);
    DisplayWinRate("Draws", results.draws, results.battles);

    std::cout << "\n";

    // Battle Statistics and Combat Actions
    ConsoleColor::Print(divider + "\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print("  BATTLE STATISTICS                 COMBAT ACTIONS\n", ConsoleColor::Color::Cyan);
    ConsoleColor::Print(divider + "\n", ConsoleColor::Color::Gray);

    std::cout << "  " << std::left << std::setw(22) << "Total Battles:" << std::right << std::setw(8) << results.battles;
    ConsoleColor::Print("    Physical Attacks:     ", ConsoleColor::Color::Red);
    std::cout << std::right << std::setw(8) << results.physicalAttacks << "\n";

    std::cout << "  " << std::left << std::setw(22) << "Total Rounds:" << std::right << std::setw(8) << results.rounds;
    ConsoleColor::Print("    Magical Attacks:      ", ConsoleColor::Color::Purple);
    std::cout << std::right << std::setw(8) << results.magicalAttacks << "\n";

    std::cout << "  " << std::left << std::setw(22) << "Completed Rounds:" << std::right << std::setw(8) << results.completedRounds;
    ConsoleColor::Print("    Healing Actions:      ", ConsoleColor::Color::Green);
    std::cout << std::right << std::setw(8) << results.healingActions << "\n";

    std::cout << "  " << std::left << std::setw(22) << "Total Turns:" << std::right << std::setw(8) << results.turns;
    ConsoleColor::Print("    Passed Turns:         ", ConsoleColor::Color::Gray);
    std::cout << std::right << std::setw(8) << results.passedTurns << "\n";

    std::cout << "  " << std::left << std::setw(22) << "Average Rounds:" << std::right << std::setw(8) << averageRounds << "\n\n";

    // Damage and Healing Statistics
    ConsoleColor::Print(divider + "\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print("  DAMAGE STATISTICS                 ", ConsoleColor::Color::Red);
    ConsoleColor::Print("HEALING STATISTICS\n", ConsoleColor::Color::Green);
    ConsoleColor::Print(divider + "\n", ConsoleColor::Color::Gray);

    ConsoleColor::Print("  Total Damage:     ", ConsoleColor::Color::Red);
    std::cout << std::right << std::setw(12) << results.totalDamage;
    ConsoleColor::Print("    Total Healing:    ", ConsoleColor::Color::Green);
    std::cout << std::right << std::setw(12) << results.totalHealing << "\n";

    ConsoleColor::Print("  Average Damage:   ", ConsoleColor::Color::Red);
    std::cout << std::right << std::setw(12) << averageDamage;
    ConsoleColor::Print("    Average Healing:  ", ConsoleColor::Color::Green);
    std::cout << std::right << std::setw(12) << averageHealing << "\n\n";

    // Resource Statistics
    ConsoleColor::Print(divider + "\n", ConsoleColor::Color::Gray);
    DisplayCentered("RESOURCE STATISTICS");
    ConsoleColor::Print(divider + "\n", ConsoleColor::Color::Gray);

    std::cout << "  " << std::left << std::setw(14) << "Resource";
    std::cout << std::right << std::setw(16) << "Consumed";
    std::cout << std::setw(18) << "Regenerated";
    std::cout << std::setw(16) << "Depletions" << "\n";

    ConsoleColor::Print("  " + std::string(64, '-') + "\n", ConsoleColor::Color::Gray);

    ConsoleColor::Print("  Health        ", ConsoleColor::Color::Red);
    std::cout << std::right << std::setw(16) << "N/A";
    std::cout << std::setw(18) << results.healthRegenerated;
    std::cout << std::setw(16) << "N/A" << "\n";

    ConsoleColor::Print("  Stamina       ", ConsoleColor::Color::Green);
    std::cout << std::right << std::setw(16) << results.staminaConsumed;
    std::cout << std::setw(18) << results.staminaRegenerated;
    std::cout << std::setw(16) << results.staminaDepletions << "\n";

    ConsoleColor::Print("  Mana          ", ConsoleColor::Color::Blue);
    std::cout << std::right << std::setw(16) << results.manaConsumed;
    std::cout << std::setw(18) << results.manaRegenerated;
    std::cout << std::setw(16) << results.manaDepletions << "\n\n";

    ConsoleColor::Print(separator + "\n\n", ConsoleColor::Color::Gray);

    std::cout << std::left << std::defaultfloat << std::setprecision(6);
}

// Displays a comparison of all simulated character class matchups.
void MassSimulation::DisplaySummary(const std::vector<MatchupResults>& matchups) const
{
    const std::string separator(displayWidth_, '=');
    const std::string divider(displayWidth_, '-');

    int totalBattles = 0;
    int totalDraws = 0;
    int totalRounds = 0;
    int totalTurns = 0;

    std::cout << std::fixed << std::setprecision(2);

    // Summary Header
    ConsoleColor::Print(separator + "\n", ConsoleColor::Color::Gray);
    DisplayCentered("MASS SIMULATION SUMMARY");
    ConsoleColor::Print(separator + "\n\n", ConsoleColor::Color::Gray);

    // Matchup Comparison
    std::cout << "  " << std::left << std::setw(28) << "Matchup";
    std::cout << std::right << std::setw(12) << "P1 Wins";
    std::cout << std::setw(12) << "P2 Wins";
    std::cout << std::setw(12) << "Draws" << "\n";

    ConsoleColor::Print("  " + std::string(64, '-') + "\n", ConsoleColor::Color::Gray);

    for (const MatchupResults& matchup : matchups)
    {
        const SimulationResults& results = matchup.results;

        float firstWinRate = CalculatePercentage(results.firstWins, results.battles);
        float secondWinRate = CalculatePercentage(results.secondWins, results.battles);
        float drawRate = CalculatePercentage(results.draws, results.battles);

        // Determine Win Rate Colors
        ConsoleColor::Color firstColor = ConsoleColor::Color::White;
        ConsoleColor::Color secondColor = ConsoleColor::Color::White;

        if (results.firstWins > results.secondWins)
        {
            firstColor = ConsoleColor::Color::Green;
            secondColor = ConsoleColor::Color::Red;
        }
        else if (results.secondWins > results.firstWins)
        {
            firstColor = ConsoleColor::Color::Red;
            secondColor = ConsoleColor::Color::Green;
        }

        // Format Win Rate Values
        std::ostringstream firstOutput;
        std::ostringstream secondOutput;
        std::ostringstream drawOutput;

        firstOutput << std::fixed << std::setprecision(2) << std::right << std::setw(11) << firstWinRate << "%";
        secondOutput << std::fixed << std::setprecision(2) << std::right << std::setw(11) << secondWinRate << "%";
        drawOutput << std::fixed << std::setprecision(2) << std::right << std::setw(11) << drawRate << "%";

        // Display Matchup Results
        std::cout << "  " << std::left << std::setw(28) << (matchup.firstName + " vs. " + matchup.secondName);

        ConsoleColor::Print(firstOutput.str(), firstColor);
        ConsoleColor::Print(secondOutput.str(), secondColor);
        ConsoleColor::Print(drawOutput.str() + "\n", ConsoleColor::Color::Yellow);

        totalBattles += results.battles;
        totalDraws += results.draws;
        totalRounds += results.rounds;
        totalTurns += results.turns;
    }

    // Overall Simulation Statistics
    int decisiveBattles = totalBattles - totalDraws;
    int expectedBattles = static_cast<int>(matchups.size()) * battlesPerMatchup_;

    float completionRate = CalculatePercentage(totalBattles, expectedBattles);
    float decisiveRate = CalculatePercentage(decisiveBattles, totalBattles);

    ConsoleColor::Print("\n" + divider + "\n", ConsoleColor::Color::Gray);
    DisplayCentered("SIMULATION STATISTICS");
    ConsoleColor::Print(divider + "\n", ConsoleColor::Color::Gray);

    std::cout << "  " << std::left << std::setw(22) << "Total Matchups:" << std::right << std::setw(8) << matchups.size();
    std::cout << "    " << std::left << std::setw(22) << "Total Battles:" << std::right << std::setw(8) << totalBattles << "\n";

    ConsoleColor::Print("  Decisive Battles:     ", ConsoleColor::Color::Green);
    std::cout << std::right << std::setw(8) << decisiveBattles;
    ConsoleColor::Print("    Total Draws:          ", ConsoleColor::Color::Yellow);
    std::cout << std::right << std::setw(8) << totalDraws << "\n";

    std::cout << "  " << std::left << std::setw(22) << "Total Rounds:" << std::right << std::setw(8) << totalRounds;
    std::cout << "    " << std::left << std::setw(22) << "Total Turns:" << std::right << std::setw(8) << totalTurns << "\n";

    std::cout << "  " << std::left << std::setw(22) << "Completion Rate:" << std::right << std::setw(7) << completionRate << "%";
    std::cout << "    " << std::left << std::setw(22) << "Decisive Rate:" << std::right << std::setw(7) << decisiveRate << "%\n\n";

    // Simulation Completion
    const std::string completionMessage = "SIMULATION COMPLETE";
    int padding = std::max(0, (displayWidth_ - static_cast<int>(completionMessage.length())) / 2);

    ConsoleColor::Print(separator + "\n", ConsoleColor::Color::Gray);
    ConsoleColor::Print(std::string(padding, ' ') + completionMessage + "\n", ConsoleColor::Color::Green);
    ConsoleColor::Print(separator + "\n\n", ConsoleColor::Color::Gray);

    std::cout << std::left << std::defaultfloat << std::setprecision(6);
}

// Displays a visual representation of a combat outcome percentage.
void MassSimulation::DisplayWinRate(const std::string& name, int wins, int battles) const
{
    float percentage = CalculatePercentage(wins, battles);

    int filled = static_cast<int>(std::round(percentage / 100.0f * barWidth_));

    filled = std::max(0, std::min(filled, barWidth_));

    // Determine Outcome Color
    ConsoleColor::Color color = ConsoleColor::Color::Green;

    if (name == "Draws")
    {
        color = ConsoleColor::Color::Yellow;
    }
    else if (wins == 0)
    {
        color = ConsoleColor::Color::Red;
    }

    // Format Outcome Name
    std::ostringstream nameOutput;

    nameOutput << "  " << std::left << std::setw(16) << name;

    ConsoleColor::Print(nameOutput.str(), color);

    // Display Win Rate Bar
    ConsoleColor::Print("[", ConsoleColor::Color::Gray);
    ConsoleColor::Print(std::string(filled, '#'), color);
    ConsoleColor::Print(std::string(barWidth_ - filled, '-'), ConsoleColor::Color::Gray);
    ConsoleColor::Print("]", ConsoleColor::Color::Gray);

    // Display Outcome Statistics
    std::ostringstream resultOutput;

    resultOutput << std::fixed << std::setprecision(2);
    resultOutput << std::right << std::setw(8) << percentage << "%";
    resultOutput << std::setw(8) << wins;
    resultOutput << (name == "Draws" ? " Draws\n" : " Wins\n");

    ConsoleColor::Print(resultOutput.str(), color);
}

// Displays centered text within the console display width.
void MassSimulation::DisplayCentered(const std::string& text) const
{
    int padding = std::max(0, (displayWidth_ - static_cast<int>(text.length())) / 2);

    ConsoleColor::Print(std::string(padding, ' ') + text + "\n", ConsoleColor::Color::Cyan);
}

//============================================================================================================================================================
//============================ SIMULATION UTILITIES ==========================================================================================================
//============================================================================================================================================================

// Calculates a percentage while preventing division by zero.
float MassSimulation::CalculatePercentage(int value, int total) const
{
    return total > 0 ? (value * 100.0f) / total : 0.0f;
}

// Returns the display name of a character class.
std::string MassSimulation::GetCharacterClassName(CharacterClass characterClass) const
{
    switch (characterClass)
    {
    case CharacterClass::Warrior: return "Warrior";
    case CharacterClass::Ranger: return "Ranger";
    case CharacterClass::Mage: return "Mage";
    case CharacterClass::Custom: return "Custom";
    default: return "None";
    }
}