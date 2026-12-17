#include "CharacterStats.h"
#include <algorithm>
#include "Health.h"
#include "Stamina.h"
#include "Mana.h"
#include "EnumLibrary.h"

// Manages a character's resources and attributes.
// Uses the Health, Stamina, and Mana classes to manage individual resources.
// Provides functions to update attributes, manage resources, and apply progression changes.

//============================================================================================================================================================
//================================ CONSTRUCTORS ==============================================================================================================
//============================================================================================================================================================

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

// Overloaded Constructors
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

//============================================================================================================================================================
//=============================== RESOURCE GETTERS ===========================================================================================================
//============================================================================================================================================================

// Resource Getters
Health& CharacterStats::GetHealth() { return health_; }
Stamina& CharacterStats::GetStamina() { return stamina_; }
Mana& CharacterStats::GetMana() { return mana_; }

// Const Resource Getters
const Health& CharacterStats::GetHealth() const { return health_; }
const Stamina& CharacterStats::GetStamina() const { return stamina_; }
const Mana& CharacterStats::GetMana() const { return mana_; }

//============================================================================================================================================================
//============================= ATTRIBUTE MANAGEMENT =========================================================================================================
//============================================================================================================================================================

// Attribute Getters
float CharacterStats::GetStrength() const { return strength_; }
float CharacterStats::GetDexterity() const { return dexterity_; }
float CharacterStats::GetIntelligence() const { return intelligence_; }
float CharacterStats::GetVitality() const { return vitality_; }
float CharacterStats::GetEndurance() const { return endurance_; }
float CharacterStats::GetWisdom() const { return wisdom_; }

// Attribute Setters (Clamped to Zero or Greater)
void CharacterStats::SetStrength(float strength) { strength_ = std::max(0.0f, strength); }
void CharacterStats::SetDexterity(float dexterity) { dexterity_ = std::max(0.0f, dexterity); }
void CharacterStats::SetIntelligence(float intelligence) { intelligence_ = std::max(0.0f, intelligence); }
void CharacterStats::SetVitality(float vitality) { vitality_ = std::max(0.0f, vitality); }
void CharacterStats::SetEndurance(float endurance) { endurance_ = std::max(0.0f, endurance); }
void CharacterStats::SetWisdom(float wisdom) { wisdom_ = std::max(0.0f, wisdom); }

//============================================================================================================================================================
//============================== RESOURCE MANAGEMENT =========================================================================================================
//============================================================================================================================================================

// Regenerates all character resources using their individual regeneration rates.
void CharacterStats::RegenerateResources()
{
    health_.RegenerateResource();
    stamina_.RegenerateResource();
    mana_.RegenerateResource();
}

// Restores all character resources to their maximum values.
void CharacterStats::RestoreAllResources()
{
    health_.SetCurrentValue(health_.GetMaxValue());
    stamina_.SetCurrentValue(stamina_.GetMaxValue());
    mana_.SetCurrentValue(mana_.GetMaxValue());
}

// Restores stamina, mana, and a portion of health after a victory.
void CharacterStats::RestoreVictoryResources()
{
    health_.RestoreResource(health_.GetMaxValue() * victoryHealthRecovery_);
    stamina_.SetCurrentValue(stamina_.GetMaxValue());
    mana_.SetCurrentValue(mana_.GetMaxValue());
}

//============================================================================================================================================================
//============================ CHARACTER PROGRESSION =========================================================================================================
//============================================================================================================================================================

// Applies universal resource and attribute increases.
void CharacterStats::ApplyLevelUp()
{
    // Increase Maximum Resources
    health_.SetMaxValue(health_.GetMaxValue() + healthLevelBonus_);
    stamina_.SetMaxValue(stamina_.GetMaxValue() + staminaLevelBonus_);
    mana_.SetMaxValue(mana_.GetMaxValue() + manaLevelBonus_);

    // Increase Attributes
    SetStrength(strength_ + attributeLevelBonus_);
    SetDexterity(dexterity_ + attributeLevelBonus_);
    SetIntelligence(intelligence_ + attributeLevelBonus_);
    SetVitality(vitality_ + attributeLevelBonus_);
    SetEndurance(endurance_ + attributeLevelBonus_);
    SetWisdom(wisdom_ + attributeLevelBonus_);
}

// Removes universal resource and attribute bonuses.
void CharacterStats::ApplyLevelDown()
{
    // Decrease Maximum Resources
    health_.SetMaxValue(std::max(1.0f, health_.GetMaxValue() - healthLevelBonus_));
    stamina_.SetMaxValue(std::max(0.0f, stamina_.GetMaxValue() - staminaLevelBonus_));
    mana_.SetMaxValue(std::max(0.0f, mana_.GetMaxValue() - manaLevelBonus_));

    // Decrease Attributes
    SetStrength(strength_ - attributeLevelBonus_);
    SetDexterity(dexterity_ - attributeLevelBonus_);
    SetIntelligence(intelligence_ - attributeLevelBonus_);
    SetVitality(vitality_ - attributeLevelBonus_);
    SetEndurance(endurance_ - attributeLevelBonus_);
    SetWisdom(wisdom_ - attributeLevelBonus_);
}

// Applies an additional attribute bonus based on character class.
void CharacterStats::ApplyClassBonus(CharacterClass characterClass)
{
    switch (characterClass)
    {
    case CharacterClass::Warrior:
        SetStrength(strength_ + classAttributeBonus_);
        break;

    case CharacterClass::Ranger:
        SetDexterity(dexterity_ + classAttributeBonus_);
        break;

    case CharacterClass::Mage:
        SetIntelligence(intelligence_ + classAttributeBonus_);
        break;

    case CharacterClass::Custom:
    case CharacterClass::None:
    default:
        break;
    }
}

// Removes the additional attribute bonus based on character class.
void CharacterStats::RemoveClassBonus(CharacterClass characterClass)
{
    switch (characterClass)
    {
    case CharacterClass::Warrior:
        SetStrength(strength_ - classAttributeBonus_);
        break;

    case CharacterClass::Ranger:
        SetDexterity(dexterity_ - classAttributeBonus_);
        break;

    case CharacterClass::Mage:
        SetIntelligence(intelligence_ - classAttributeBonus_);
        break;

    case CharacterClass::Custom:
    case CharacterClass::None:
    default:
        break;
    }
}