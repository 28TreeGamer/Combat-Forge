#pragma once

#include "Character.h"
#include "CharacterClass.h"

// Provides predefined stats for different character classes.
// Assigns resources and attributes based on the selected character class.
// Uses these templates to create random opponents for combat.

class CharacterTemplate
{
public:
    // Template Management
    static void ApplyTemplate(
        Character& character, CharacterClass characterClass);

    // Random Character Generation
    static CharacterClass GetRandomClass();
    static Character GenerateRandomOpponent();

private:
    // Class Templates
    static void ApplyWarriorTemplate(Character& character);
    static void ApplyRangerTemplate(Character& character);
    static void ApplyMageTemplate(Character& character);
};