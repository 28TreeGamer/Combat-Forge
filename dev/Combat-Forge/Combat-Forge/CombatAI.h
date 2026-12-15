#pragma once

#include <random>
#include "Character.h"
#include "Health.h"
#include "EnumLibrary.h"
#include "CombatSystem.h"

// Controls combat decisions for AI opponents.
// Uses weighted probabilities based on character class and current health.
// Uses CombatSystem to determine which actions the character can perform.

class CombatAI
{
public:
    //============================================================================================================================================================
    //============================== COMBAT DECISION =============================================================================================================
    //============================================================================================================================================================

    // Selects a combat action based on character class, health, and available resources.
    static CombatAction SelectAction(const Character& character)
    {
        // Validate Character Status
        if (character.IsDefeated())
        {
            return CombatAction::PassTurn;
        }

        // Retrieve Character Health
        const Health& health = character.GetStats().GetHealth();
        float healthPercentage = health.GetCurrentValue() / health.GetMaxValue();

        // Initialize Action Weights
        int physicalWeight = 0;
        int magicalWeight = 0;
        int healingWeight = 0;

        GetActionWeights(character.GetCharacterClass(), physicalWeight, magicalWeight, healingWeight);

        // Adjust Healing Probability
        if (health.IsFull())
        {
            healingWeight = 0;
        }
        else if (healthPercentage <= 0.25f)
        {
            healingWeight *= 5;
        }
        else if (healthPercentage <= 0.50f)
        {
            healingWeight *= 3;
        }

        // Validate Available Combat Resources
        if (!CombatSystem::CanPerformPhysicalAttack(character))
        {
            physicalWeight = 0;
        }

        if (!CombatSystem::CanPerformMagicalAttack(character))
        {
            magicalWeight = 0;
        }

        if (!CombatSystem::CanPerformHealing(character))
        {
            healingWeight = 0;
        }

        // Pass Turn When No Actions Are Available
        if (physicalWeight == 0 && magicalWeight == 0 && healingWeight == 0)
        {
            return CombatAction::PassTurn;
        }

        // Random Action Selection
        static std::random_device randomDevice;
        static std::mt19937 generator(randomDevice());

        std::discrete_distribution<int> distribution(
            {
                static_cast<double>(physicalWeight),
                static_cast<double>(magicalWeight),
                static_cast<double>(healingWeight)
            });

        // Return Selected Combat Action
        switch (distribution(generator))
        {
        case 0:
            return CombatAction::PhysicalAttack;

        case 1:
            return CombatAction::MagicalAttack;

        case 2:
            return CombatAction::Heal;

        default:
            return CombatAction::PassTurn;
        }
    }

private:
    //============================================================================================================================================================
    //============================== ACTION PROBABILITIES ========================================================================================================
    //============================================================================================================================================================

    // Assigns base combat action weights based on the character class.
    static void GetActionWeights(CharacterClass characterClass, int& physicalWeight, int& magicalWeight, int& healingWeight)
    {
        switch (characterClass)
        {
        case CharacterClass::Warrior:
            physicalWeight = 80;
            magicalWeight = 10;
            healingWeight = 10;
            break;

        case CharacterClass::Ranger:
            physicalWeight = 70;
            magicalWeight = 10;
            healingWeight = 20;
            break;

        case CharacterClass::Mage:
            physicalWeight = 10;
            magicalWeight = 75;
            healingWeight = 15;
            break;

        case CharacterClass::Custom:
        case CharacterClass::None:
        default:
            physicalWeight = 40;
            magicalWeight = 40;
            healingWeight = 20;
            break;
        }
    }
};