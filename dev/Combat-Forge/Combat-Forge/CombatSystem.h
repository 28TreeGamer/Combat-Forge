#pragma once

#include "Character.h"

class CombatSystem
{
public:
    // Damage Calculations
    static float CalculatePhysicalDamage( const Character& attacker, float baseDamage = 0.0f);

    static float CalculateMagicalDamage( const Character& attacker, float baseDamage = 0.0f);

    // Healing Calculations
    static float CalculateHealing( const Character& healer, float baseHealing = 0.0f);

    // Combat Effects
    static float ApplyDamage(Character& target, float damage);
    static float ApplyHealing(Character& target, float healing);

private:
    // Attribute Multipliers
    static constexpr float physicalDamageMultiplier_ = 2.0f;
    static constexpr float magicalDamageMultiplier_ = 2.0f;
    static constexpr float healingMultiplier_ = 1.5f;
};