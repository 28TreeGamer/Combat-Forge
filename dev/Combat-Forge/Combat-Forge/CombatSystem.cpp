#include "CombatSystem.h"
#include <algorithm>

// Damage Calculations
float CombatSystem::CalculatePhysicalDamage(
    const Character& attacker, float baseDamage)
{
    const CharacterStats& stats = attacker.GetStats();

    float damage = std::max(0.0f, baseDamage)
        + (stats.GetStrength() * physicalDamageMultiplier_);

    return std::max(0.0f, damage);
}

float CombatSystem::CalculateMagicalDamage(
    const Character& attacker, float baseDamage)
{
    const CharacterStats& stats = attacker.GetStats();

    float damage = std::max(0.0f, baseDamage)
        + (stats.GetIntelligence() * magicalDamageMultiplier_);

    return std::max(0.0f, damage);
}

// Healing Calculations
float CombatSystem::CalculateHealing(
    const Character& healer, float baseHealing)
{
    const CharacterStats& stats = healer.GetStats();

    float healing = std::max(0.0f, baseHealing)
        + (stats.GetWisdom() * healingMultiplier_);

    return std::max(0.0f, healing);
}

// Combat Effects
float CombatSystem::ApplyDamage(Character& target, float damage)
{
    if (damage <= 0.0f)
    {
        return 0.0f;
    }

    Health& health = target.GetStats().GetHealth();

    float previousHealth = health.GetCurrentValue();

    health.ModifyResource(-damage);

    return previousHealth - health.GetCurrentValue();
}

float CombatSystem::ApplyHealing(Character& target, float healing)
{
    if (healing <= 0.0f)
    {
        return 0.0f;
    }

    Health& health = target.GetStats().GetHealth();

    float previousHealth = health.GetCurrentValue();

    health.RestoreResource(healing);

    return health.GetCurrentValue() - previousHealth;
}