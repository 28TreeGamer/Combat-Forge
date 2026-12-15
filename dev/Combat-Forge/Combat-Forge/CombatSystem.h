#pragma once

#include <algorithm>
#include "Character.h"
#include "CharacterStats.h"
#include "Health.h"

// Manages combat calculations and resource costs.
// Uses character attributes to calculate damage and healing.
// Provides functions to apply combat effects and manage resource consumption.

class CombatSystem
{
public:
    //===========================================================================================================================================================
    //============================== DAMAGE CALCULATIONS ========================================================================================================
    //===========================================================================================================================================================

    // Calculates physical damage based on base damage and the attacker's strength.
    static float CalculatePhysicalDamage(const Character& attacker, float baseDamage = 0.0f)
    {
        const CharacterStats& stats = attacker.GetStats();
        float damage = std::max(0.0f, baseDamage) + (stats.GetStrength() * physicalDamageMultiplier_);
        return std::max(0.0f, damage);
    }

    // Calculates magical damage based on base damage and the attacker's intelligence.
    static float CalculateMagicalDamage(const Character& attacker, float baseDamage = 0.0f)
    {
        const CharacterStats& stats = attacker.GetStats();
        float damage = std::max(0.0f, baseDamage) + (stats.GetIntelligence() * magicalDamageMultiplier_);
        return std::max(0.0f, damage);
    }

    //===========================================================================================================================================================
    //============================== HEALING CALCULATIONS =======================================================================================================
    //===========================================================================================================================================================

    // Calculates healing based on base healing and the healer's wisdom.
    static float CalculateHealing(const Character& healer, float baseHealing = 0.0f)
    {
        const CharacterStats& stats = healer.GetStats();
        float healing = std::max(0.0f, baseHealing) + (stats.GetWisdom() * healingMultiplier_);
        return std::max(0.0f, healing);
    }

    //===========================================================================================================================================================
    //============================== COMBAT EFFECTS =============================================================================================================
    //===========================================================================================================================================================

    // Applies damage to the target and returns the actual amount of health lost.
    static float ApplyDamage(Character& target, float damage)
    {
        // Validate Damage Amount
        if (damage <= 0.0f)
        {
            return 0.0f;
        }

        // Retrieve Target Health
        Health& health = target.GetStats().GetHealth();
        float previousHealth = health.GetCurrentValue();

        // Apply Damage
        health.ModifyResource(-damage);

        // Return Actual Damage
        return previousHealth - health.GetCurrentValue();
    }

    // Applies healing to the target and returns the actual amount of health restored.
    static float ApplyHealing(Character& target, float healing)
    {
        // Validate Healing Amount
        if (healing <= 0.0f)
        {
            return 0.0f;
        }

        // Retrieve Target Health
        Health& health = target.GetStats().GetHealth();
        float previousHealth = health.GetCurrentValue();

        // Apply Healing
        health.RestoreResource(healing);

        // Return Actual Healing
        return health.GetCurrentValue() - previousHealth;
    }

    //==========================================================================================================================================================
    //============================== COMBAT RESOURCE VALIDATION ================================================================================================
    //==========================================================================================================================================================

    // Determines whether the attacker has enough stamina to perform a physical attack.
    static bool CanPerformPhysicalAttack(const Character& attacker)
    {
        return attacker.GetStats().GetStamina().CanConsumeResource(physicalAttackCost_);
    }

    // Determines whether the attacker has enough mana to perform a magical attack.
    static bool CanPerformMagicalAttack(const Character& attacker)
    {
        return attacker.GetStats().GetMana().CanConsumeResource(magicalAttackCost_);
    }

    // Determines whether the healer has enough mana to perform a healing action.
    static bool CanPerformHealing(const Character& healer)
    {
        return healer.GetStats().GetMana().CanConsumeResource(healingCost_);
    }

    //==========================================================================================================================================================
    //============================== COMBAT RESOURCE CONSUMPTION ===============================================================================================
    //==========================================================================================================================================================

    // Consumes the stamina required to perform a physical attack.
    static bool ConsumePhysicalAttackCost(Character& attacker)
    {
        return attacker.GetStats().GetStamina().ConsumeResource(physicalAttackCost_);
    }

    // Consumes the mana required to perform a magical attack.
    static bool ConsumeMagicalAttackCost(Character& attacker)
    {
        return attacker.GetStats().GetMana().ConsumeResource(magicalAttackCost_);
    }

    // Consumes the mana required to perform a healing action.
    static bool ConsumeHealingCost(Character& healer)
    {
        return healer.GetStats().GetMana().ConsumeResource(healingCost_);
    }

    //===========================================================================================================================================================
    //============================== COMBAT RESOURCE COST GETTERS ===============================================================================================
    //===========================================================================================================================================================

    static float GetPhysicalAttackCost() { return physicalAttackCost_; }
    static float GetMagicalAttackCost() { return magicalAttackCost_; }
    static float GetHealingCost() { return healingCost_; }

private:
    //============================================================================================================================================================
    //============================== COMBAT CONSTANTS ============================================================================================================
    //============================================================================================================================================================

    // Attribute Multipliers
    static constexpr float physicalDamageMultiplier_ = 2.0f;
    static constexpr float magicalDamageMultiplier_ = 2.0f;
    static constexpr float healingMultiplier_ = 1.5f;

    // Combat Resource Costs
    static constexpr float physicalAttackCost_ = 35.0f;
    static constexpr float magicalAttackCost_ = 25.0f;
    static constexpr float healingCost_ = 30.0f;
};