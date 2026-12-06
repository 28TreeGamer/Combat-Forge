#pragma once

#include "Character.h"
#include "CharacterClass.h"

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