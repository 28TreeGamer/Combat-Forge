#include "CharacterStats.h"
#include <algorithm>

// Default Constructor
CharacterStats::CharacterStats() : 
    health_(),
    stamina_(),
    mana_(),
    strength_(10.0f),
    dexterity_(10.0f),
    intelligence_(10.0f),
    vitality_(10.0f),
    endurance_(10.0f),
    wisdom_(10.0f)
{}

// Overloaded Constructor
CharacterStats::CharacterStats(const Health& health, const Stamina& stamina, const Mana& mana) : 
    health_(health),
    stamina_(stamina),
    mana_(mana),
    strength_(10.0f),
    dexterity_(10.0f),
    intelligence_(10.0f),
    vitality_(10.0f),
    endurance_(10.0f),
    wisdom_(10.0f)
{}

CharacterStats::CharacterStats(const Health& health, const Stamina& stamina, const Mana& mana, float strength, float dexterity, float intelligence, float vitality, float endurance, float wisdom) : 
    health_(health),
    stamina_(stamina),
    mana_(mana),
    strength_(strength),
    dexterity_(dexterity),
    intelligence_(intelligence),
    vitality_(vitality),
    endurance_(endurance),
    wisdom_(wisdom)
{}

// Resource Getters
Health& CharacterStats::GetHealth() { return health_; }
Stamina& CharacterStats::GetStamina() { return stamina_; }
Mana& CharacterStats::GetMana() { return mana_; }

// Const Resource Getters
const Health& CharacterStats::GetHealth() const { return health_; }
const Stamina& CharacterStats::GetStamina() const { return stamina_; }
const Mana& CharacterStats::GetMana() const { return mana_; }

// Attribute Getters
float CharacterStats::GetStrength() const { return strength_; }
float CharacterStats::GetDexterity() const { return dexterity_; }
float CharacterStats::GetIntelligence() const { return intelligence_; }
float CharacterStats::GetVitality() const { return vitality_; }
float CharacterStats::GetEndurance() const { return endurance_; }
float CharacterStats::GetWisdom() const { return wisdom_; }

// Attribute Setters    - clamped to not go below 0
void CharacterStats::SetStrength(float strength) { strength_ = std::max(0.0f, strength); }
void CharacterStats::SetDexterity(float dexterity) { dexterity_ = std::max(0.0f, dexterity); }
void CharacterStats::SetIntelligence(float intelligence) { intelligence_ = std::max(0.0f, intelligence); }
void CharacterStats::SetVitality(float vitality) { vitality_ = std::max(0.0f, vitality); }
void CharacterStats::SetEndurance(float endurance) { endurance_ = std::max(0.0f, endurance); }
void CharacterStats::SetWisdom(float wisdom) { wisdom_ = std::max(0.0f, wisdom); }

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