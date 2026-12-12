#pragma once

#include "Health.h"
#include "Stamina.h"
#include "Mana.h"
#include "CharacterClass.h"

// Manages a character's resources and attributes.
// Uses the Health, Stamina, and Mana classes to manage individual resources.
// Provides functions to update attributes, manage resources, and apply progression changes.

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
    void RestoreVictoryResources();

    // Character Progression
    void ApplyLevelUp();
    void ApplyLevelDown();
    void ApplyClassBonus(CharacterClass characterClass);
    void RemoveClassBonus(CharacterClass characterClass);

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

    // Progression Constants
    static constexpr float healthLevelBonus_ = 10.0f;
    static constexpr float staminaLevelBonus_ = 5.0f;
    static constexpr float manaLevelBonus_ = 5.0f;
    static constexpr float attributeLevelBonus_ = 1.0f;
    static constexpr float classAttributeBonus_ = 5.0f;
    static constexpr float victoryHealthRecovery_ = 0.25f;
};