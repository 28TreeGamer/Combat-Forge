#include "CombatSystem.h"
#include <algorithm>

// Manages combat calculations and resource costs.
// Uses character attributes to calculate damage and healing.
// Provides functions to apply combat effects and manage resource consumption.

//==============================================================================
//============================ DAMAGE CALCULATIONS =============================
//==============================================================================

// Calculates physical damage based on base damage and the attacker's strength.
float CombatSystem::CalculatePhysicalDamage(const Character& attacker, float baseDamage)
{
    const CharacterStats& stats = attacker.GetStats();
    float damage = std::max(0.0f, baseDamage) + (stats.GetStrength() * physicalDamageMultiplier_);
    return std::max(0.0f, damage);
}

// Calculates magical damage based on base damage and the attacker's intelligence.
float CombatSystem::CalculateMagicalDamage(const Character& attacker, float baseDamage)
{
    const CharacterStats& stats = attacker.GetStats();
    float damage = std::max(0.0f, baseDamage) + (stats.GetIntelligence() * magicalDamageMultiplier_);
    return std::max(0.0f, damage);
}

//==============================================================================
//============================ HEALING CALCULATIONS ============================
//==============================================================================

// Calculates healing based on base healing and the healer's wisdom.
float CombatSystem::CalculateHealing(const Character& healer, float baseHealing)
{
    const CharacterStats& stats = healer.GetStats();
    float healing = std::max(0.0f, baseHealing) + (stats.GetWisdom() * healingMultiplier_);
    return std::max(0.0f, healing);
}

//==============================================================================
//=============================== COMBAT EFFECTS ===============================
//==============================================================================

// Applies damage to the target and returns the actual amount of health lost.
float CombatSystem::ApplyDamage(Character& target, float damage)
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
float CombatSystem::ApplyHealing(Character& target, float healing)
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

//==============================================================================
//========================= COMBAT RESOURCE VALIDATION ==========================
//==============================================================================

// Determines whether the attacker has enough stamina to perform a physical attack.
bool CombatSystem::CanPerformPhysicalAttack(const Character& attacker)
{
    return attacker.GetStats().GetStamina().CanConsumeResource(physicalAttackCost_);
}

// Determines whether the attacker has enough mana to perform a magical attack.
bool CombatSystem::CanPerformMagicalAttack(const Character& attacker)
{
    return attacker.GetStats().GetMana().CanConsumeResource(magicalAttackCost_);
}

// Determines whether the healer has enough mana to perform a healing action.
bool CombatSystem::CanPerformHealing(const Character& healer)
{
    return healer.GetStats().GetMana().CanConsumeResource(healingCost_);
}

//==============================================================================
//======================== COMBAT RESOURCE CONSUMPTION ==========================
//==============================================================================

// Consumes the stamina required to perform a physical attack.
bool CombatSystem::ConsumePhysicalAttackCost(Character& attacker)
{
    return attacker.GetStats().GetStamina().ConsumeResource(physicalAttackCost_);
}

// Consumes the mana required to perform a magical attack.
bool CombatSystem::ConsumeMagicalAttackCost(Character& attacker)
{
    return attacker.GetStats().GetMana().ConsumeResource(magicalAttackCost_);
}

// Consumes the mana required to perform a healing action.
bool CombatSystem::ConsumeHealingCost(Character& healer)
{
    return healer.GetStats().GetMana().ConsumeResource(healingCost_);
}