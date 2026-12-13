#pragma once

#include "Character.h"
#include "CombatAction.h"

// Controls combat decisions for AI opponents.
// Uses weighted probabilities based on character class and current health.
// Uses CombatSystem to determine which actions the character can perform.

class CombatAI
{
public:
    // Combat Decision
    static CombatAction SelectAction(const Character& character);

private:
    // Action Probabilities
    static void GetActionWeights(CharacterClass characterClass, int& physicalWeight, int& magicalWeight, int& healingWeight);
};