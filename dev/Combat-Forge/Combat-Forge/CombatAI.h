#pragma once

#include "Character.h"
#include "CombatAction.h"

class CombatAI
{
public:
    // Combat Decision
    static CombatAction SelectAction(const Character& character);

private:
    // Action Probabilities
    static void GetActionWeights(
        CharacterClass characterClass,
        int& physicalWeight,
        int& magicalWeight,
        int& healingWeight);
};