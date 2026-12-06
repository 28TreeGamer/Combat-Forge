#include "CombatAI.h"
#include <random>

// Combat Decision
CombatAction CombatAI::SelectAction(const Character& character)
{
    if (character.IsDefeated())
    {
        return CombatAction::PassTurn;
    }

    const Health& health = character.GetStats().GetHealth();

    float healthPercentage = health.GetCurrentValue()
        / health.GetMaxValue();

    int physicalWeight = 0;
    int magicalWeight = 0;
    int healingWeight = 0;

    GetActionWeights(
        character.GetCharacterClass(),
        physicalWeight,
        magicalWeight,
        healingWeight);

    // Adjust Healing Probability
    if (health.IsFull())
    {
        healingWeight = 0;
    }
    else if (healthPercentage <= 0.25f)
    {
        healingWeight *= 5;
    }
    else if (healthPercentage <= 0.50f)
    {
        healingWeight *= 3;
    }

    // Random Action Selection
    static std::random_device randomDevice;
    static std::mt19937 generator(randomDevice());

    std::discrete_distribution<int> distribution(
        {
            static_cast<double>(physicalWeight),
            static_cast<double>(magicalWeight),
            static_cast<double>(healingWeight)
        });

    switch (distribution(generator))
    {
    case 0:
        return CombatAction::PhysicalAttack;

    case 1:
        return CombatAction::MagicalAttack;

    case 2:
        return CombatAction::Heal;

    default:
        return CombatAction::PassTurn;
    }
}

// Action Probabilities
void CombatAI::GetActionWeights(
    CharacterClass characterClass,
    int& physicalWeight,
    int& magicalWeight,
    int& healingWeight)
{
    switch (characterClass)
    {
    case CharacterClass::Warrior:
        physicalWeight = 80;
        magicalWeight = 10;
        healingWeight = 10;
        break;

    case CharacterClass::Ranger:
        physicalWeight = 70;
        magicalWeight = 10;
        healingWeight = 20;
        break;

    case CharacterClass::Mage:
        physicalWeight = 10;
        magicalWeight = 75;
        healingWeight = 15;
        break;

    case CharacterClass::Custom:
    case CharacterClass::None:
    default:
        physicalWeight = 40;
        magicalWeight = 40;
        healingWeight = 20;
        break;
    }
}