#include "Character.h"

// Represents an individual character within the program.
// Stores the character's name, class, and stats.
// Uses CharacterStats to manage resources and attributes.

// Constructors
Character::Character() :
    name_("Default Character"),
    stats_(),
    characterClass_(CharacterClass::None)
{}

Character::Character(const std::string& name) :
    name_(name),
    stats_(),
    characterClass_(CharacterClass::None)
{}

Character::Character(const std::string& name, const CharacterStats& stats) :
    name_(name),
    stats_(stats),
    characterClass_(CharacterClass::None)
{}

Character::Character(const std::string& name, CharacterClass characterClass) :
    name_(name),
    stats_(),
    characterClass_(characterClass)
{}

// Getters
const std::string& Character::GetName() const { return name_; }

CharacterStats& Character::GetStats() { return stats_; }

const CharacterStats& Character::GetStats() const { return stats_; }

CharacterClass Character::GetCharacterClass() const { return characterClass_; }

std::string Character::GetCharacterClassName() const
{
    switch (characterClass_)
    {
    case CharacterClass::Custom:
        return "Custom";

    case CharacterClass::Warrior:
        return "Warrior";

    case CharacterClass::Ranger:
        return "Ranger";

    case CharacterClass::Mage:
        return "Mage";

    case CharacterClass::None:
    default:
        return "None";
    }
}

// Setters
void Character::SetName(const std::string& name) { name_ = name; }

void Character::SetCharacterClass(CharacterClass characterClass)
{
    characterClass_ = characterClass;
}

// Character Status
bool Character::IsAlive() const { return stats_.GetHealth().IsAlive(); }

bool Character::IsDefeated() const { return stats_.GetHealth().IsDefeated(); }