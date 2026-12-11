#pragma once

#include "Health.h"
#include "Stamina.h"
#include "Mana.h"

// Manages a character's resources and attributes.
// Uses the Health, Stamina, and Mana classes to manage individual resources.
// Provides functions to update attributes, regenerate resources, and restore resources.

class CharacterStats
{
public:
    // Constructors
    CharacterStats();
    CharacterStats(const Health& health, const Stamina& stamina, const Mana& mana);
    CharacterStats(const Health& health, const Stamina& stamina, const Mana& mana, float strength, float dexterity, float intelligence, float vitality, float endurance, float wisdom);

    // Resource Getters
    Health& GetHealth();
    Stamina& GetStamina();
    Mana& GetMana();

    // Const Resource Getters
    const Health& GetHealth() const;
    const Stamina& GetStamina() const;
    const Mana& GetMana() const;

    // Attribute Getters
    float GetStrength() const;
    float GetDexterity() const;
    float GetIntelligence() const;
    float GetVitality() const;
    float GetEndurance() const;
    float GetWisdom() const;

    // Attribute Setters
    void SetStrength(float strength);
    void SetDexterity(float dexterity);
    void SetIntelligence(float intelligence);
    void SetVitality(float vitality);
    void SetEndurance(float endurance);
    void SetWisdom(float wisdom);

    // Resource Management
    void RegenerateResources();
    void RestoreAllResources();

private:
    // Resource Fields
    Health health_;
    Stamina stamina_;
    Mana mana_;

    // Attribute Fields
    float strength_;
    float dexterity_;
    float intelligence_;
    float vitality_;
    float endurance_;
    float wisdom_;
};