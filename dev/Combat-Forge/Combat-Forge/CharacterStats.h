#pragma once
#include "Health.h"
#include "Stamina.h"
#include "Mana.h"

class CharacterStats
{
public:
    // Default Constructor
    CharacterStats();

    // Overloaded Constructor
    CharacterStats(const Health& health,
        const Stamina& stamina,
        const Mana& mana);

    // Resource Getters
    Health& GetHealth();
    Stamina& GetStamina();
    Mana& GetMana();

    // Const Resource Getters
    const Health& GetHealth() const;
    const Stamina& GetStamina() const;
    const Mana& GetMana() const;

    // Resource Regeneration
    void RegenerateResources();

    // Resource Restoration
    void RestoreAllResources();

private:
    // Resource Variables
    Health health_;
    Stamina stamina_;
    Mana mana_;
};