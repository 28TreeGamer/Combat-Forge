#pragma once

#include <string>
#include "CharacterStats.h"
#include "CharacterClass.h"

// Represents an individual character within the program.
// Stores the character's name, class, and stats.
// Uses CharacterStats to manage resources and attributes.

class Character
{
public:
    // Constructors
    Character();
    Character(const std::string& name);
    Character(const std::string& name, const CharacterStats& stats);
    Character(const std::string& name, CharacterClass characterClass);

    // Getters
    const std::string& GetName() const;
    CharacterStats& GetStats();
    const CharacterStats& GetStats() const;
    CharacterClass GetCharacterClass() const;
    std::string GetCharacterClassName() const;

    // Setters
    void SetName(const std::string& name);
    void SetCharacterClass(CharacterClass characterClass);

    // Character Status
    bool IsAlive() const;
    bool IsDefeated() const;

private:
    std::string name_;
    CharacterStats stats_;
    CharacterClass characterClass_;
};