#include "Character.h"

// Default Constructor
Character::Character()
    : name("Default Character")
{}

// Overloaded Constructor
Character::Character(const std::string& name_)
    : name(name_)
{}

// Getters
std::string Character::GetName() const
{
    return name;
}

// Setters
void Character::SetName(const std::string& name_)
{
    name = name_;
}
