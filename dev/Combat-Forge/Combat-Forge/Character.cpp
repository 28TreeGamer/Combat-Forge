#include "Character.h"

// Default Constructor
Character::Character() :
    name_("Default Character"),
    stats_()
{}

// Overloaded Constructors
Character::Character(const std::string& name) :
    name_(name),
    stats_()
{}

Character::Character(const std::string& name, const CharacterStats& stats) :
    name_(name),
    stats_(stats)
{}

// Getters
const std::string& Character::GetName() const { return name_; }
CharacterStats& Character::GetStats() { return stats_; }

// Const Getters
const CharacterStats& Character::GetStats() const { return stats_; }

// Setters
void Character::SetName(const std::string& name) { name_ = name; }

// Character Status
bool Character::IsAlive() const { return stats_.GetHealth().IsAlive(); }
bool Character::IsDefeated() const { return stats_.GetHealth().IsDefeated(); }