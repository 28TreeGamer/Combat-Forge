#include "CharacterStats.h"

// Default Constructor
CharacterStats::CharacterStats()
    : health_(),
    stamina_(),
    mana_()
{}

// Overloaded Constructor
CharacterStats::CharacterStats(const Health& health,
    const Stamina& stamina,
    const Mana& mana)
    : health_(health),
    stamina_(stamina),
    mana_(mana)
{}

// Resource Getters
Health& CharacterStats::GetHealth()
{
    return health_;
}

Stamina& CharacterStats::GetStamina()
{
    return stamina_;
}

Mana& CharacterStats::GetMana()
{
    return mana_;
}

// Const Resource Getters
const Health& CharacterStats::GetHealth() const
{
    return health_;
}

const Stamina& CharacterStats::GetStamina() const
{
    return stamina_;
}

const Mana& CharacterStats::GetMana() const
{
    return mana_;
}

// Resource Regeneration (Action-Based)
void CharacterStats::RegenerateResources()
{
    health_.RegenerateResource();
    stamina_.RegenerateResource();
    mana_.RegenerateResource();
}

// Resource Restoration
void CharacterStats::RestoreAllResources()
{
    health_.SetCurrentValue(health_.GetMaxValue());
    stamina_.SetCurrentValue(stamina_.GetMaxValue());
    mana_.SetCurrentValue(mana_.GetMaxValue());
}