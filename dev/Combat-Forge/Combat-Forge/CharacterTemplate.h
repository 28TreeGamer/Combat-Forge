#pragma once

#include <random>
#include "Character.h"
#include "CharacterStats.h"
#include "Health.h"
#include "Stamina.h"
#include "Mana.h"
#include "EnumLibrary.h"

// Provides predefined stats for different character classes.
// Assigns resources and attributes based on the selected character class.
// Uses these templates to create random opponents for combat.

class CharacterTemplate
{
public:
    //============================================================================================================================================================
    //============================== TEMPLATE MANAGEMENT =========================================================================================================
    //============================================================================================================================================================

    void static ApplyTemplate(Character& character, CharacterClass characterClass)
    {
        character.SetCharacterClass(characterClass);

        switch (characterClass)
        {
        case CharacterClass::Warrior:
            ApplyWarriorTemplate(character);
            break;
        case CharacterClass::Ranger:
            ApplyRangerTemplate(character);
            break;
        case CharacterClass::Mage:
            ApplyMageTemplate(character);
            break;
        case CharacterClass::Custom:
        case CharacterClass::None:
            break;
        }
    }

    //============================================================================================================================================================
    //============================== RANDOM CHARACTER GENERATION =================================================================================================
    //============================================================================================================================================================

    static CharacterClass GetRandomClass()
    {
        static std::random_device randomDevice;
        static std::mt19937 generator(randomDevice());

        std::uniform_int_distribution<int> distribution(0, 2);

        switch (distribution(generator))
        {
        case 0:
            return CharacterClass::Warrior;
        case 1:
            return CharacterClass::Ranger;
        default:
            return CharacterClass::Mage;
        }
    }

    static Character GenerateRandomOpponent(int playerLevel)
    {
        static std::random_device randomDevice;
        static std::mt19937 generator(randomDevice());

        // Determine Enemy Level Range
        int minimumLevel = playerLevel - 2;
        int maximumLevel = playerLevel + 1;

        if (minimumLevel < 1)
            minimumLevel = 1;

        std::uniform_int_distribution<int> distribution(minimumLevel, maximumLevel);
        int enemyLevel = distribution(generator);

        // Generate Random Opponent
        Character opponent("Random Opponent");
        CharacterClass characterClass = GetRandomClass();
        ApplyTemplate(opponent, characterClass);

        // Scale Opponent
        while (opponent.GetLevel() < enemyLevel)
            opponent.LevelUp();

        opponent.GetStats().RestoreAllResources();

        return opponent;
    }

private:
    //=========================================================================================================================================================
    //============================== CLASS TEMPLATES ==========================================================================================================
    //=========================================================================================================================================================

    // Warrior Template
    static void ApplyWarriorTemplate(Character& character)
    {
        CharacterStats& stats = character.GetStats();

        // Resources
        stats.GetHealth() = Health(200.0f, 200.0f, 0.0f);
        stats.GetStamina() = Stamina(100.0f, 100.0f, 25.0f);
        stats.GetMana() = Mana(50.0f, 50.0f, 2.0f);

        // Attributes
        stats.SetStrength(31.0f);
        stats.SetDexterity(10.0f);
        stats.SetIntelligence(5.0f);
        stats.SetVitality(15.0f);
        stats.SetEndurance(15.0f);
        stats.SetWisdom(5.0f);
    }

    // Ranger Template
    static void ApplyRangerTemplate(Character& character)
    {
        CharacterStats& stats = character.GetStats();

        // Resources
        stats.GetHealth() = Health(175.0f, 175.0f, 6.5f);
        stats.GetStamina() = Stamina(150.0f, 150.0f, 30.0f);
        stats.GetMana() = Mana(150.0f, 150.0f, 25.0f);

        // Attributes
        stats.SetStrength(25.0f);
        stats.SetDexterity(20.0f);
        stats.SetIntelligence(51.0f);
        stats.SetVitality(10.0f);
        stats.SetEndurance(15.0f);
        stats.SetWisdom(32.0f);
    }

    // Mage Template
    static void ApplyMageTemplate(Character& character)
    {
        CharacterStats& stats = character.GetStats();

        // Resources
        stats.GetHealth() = Health(125.0f, 125.0f, 0.0f);
        stats.GetStamina() = Stamina(75.0f, 75.0f, 5.0f);
        stats.GetMana() = Mana(53.0f, 53.0f, 3.0f);

        // Attributes
        stats.SetStrength(5.0f);
        stats.SetDexterity(5.0f);
        stats.SetIntelligence(53.0f);
        stats.SetVitality(5.0f);
        stats.SetEndurance(5.0f);
        stats.SetWisdom(20.0f);
    }
};