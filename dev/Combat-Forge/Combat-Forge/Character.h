#pragma once
#include <string>
#include "CharacterStats.h"

class Character
{
public:
    // Default Constructor
    Character();

    // Overloaded Constructors
    Character(const std::string& name);
    Character(const std::string& name, const CharacterStats& stats);

    // Getters
    const std::string& GetName() const;
    CharacterStats& GetStats();

    // Const Getters
    const CharacterStats& GetStats() const;

    // Setters
    void SetName(const std::string& name);

    // Character Status
    bool IsAlive() const;
    bool IsDefeated() const;

private:
    // Character Fields
    std::string name_;

    // Character Stats Fields
    CharacterStats stats_;
};