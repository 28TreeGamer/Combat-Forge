#pragma once

#include "Character.h"

// Manages combat calculations and resource costs.
// Uses character attributes to calculate damage and healing.
// Provides functions to apply combat effects and manage resource consumption.

class CombatSystem
{
public:
    // Damage Calculations
    static float CalculatePhysicalDamage(const Character& attacker, float baseDamage = 0.0f);
    static float CalculateMagicalDamage(const Character& attacker, float baseDamage = 0.0f);

    // Healing Calculations
    static float CalculateHealing(const Character& healer, float baseHealing = 0.0f);

    // Combat Effects
    static float ApplyDamage(Character& target, float damage);
    static float ApplyHealing(Character& target, float healing);

    // Combat Resource Validation
    static bool CanPerformPhysicalAttack(const Character& attacker);
    static bool CanPerformMagicalAttack(const Character& attacker);
    static bool CanPerformHealing(const Character& healer);

    // Combat Resource Consumption
    static bool ConsumePhysicalAttackCost(Character& attacker);
    static bool ConsumeMagicalAttackCost(Character& attacker);
    static bool ConsumeHealingCost(Character& healer);

    // Combat Resource Cost Getters
    static float GetPhysicalAttackCost() { return physicalAttackCost_; }
    static float GetMagicalAttackCost() { return magicalAttackCost_; }
    static float GetHealingCost() { return healingCost_; }

private:
    // Attribute Multipliers
    static constexpr float physicalDamageMultiplier_ = 2.0f;
    static constexpr float magicalDamageMultiplier_ = 2.0f;
    static constexpr float healingMultiplier_ = 1.5f;

    // Combat Resource Costs
    static constexpr float physicalAttackCost_ = 35.0f;
    static constexpr float magicalAttackCost_ = 25.0f;
    static constexpr float healingCost_ = 30.0f;
};