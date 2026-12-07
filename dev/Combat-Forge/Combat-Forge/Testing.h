#pragma once
#include <iostream>
#include "CharacterStats.h"
#include "Character.h"
#include "CharacterClass.h"
#include "CharacterTemplate.h"
#include "CombatSystem.h"
#include "CombatAction.h"
#include "CombatAI.h"

// Test funtions were generated with AI assistance. 
// All the test were reviewd and exectured by me
// This is a temp file and will be replaced or removed latter

// ==================================================
// Character Stats Tests
// ==================================================

// Default Constructor Test
inline void TestCharacterStatsDefault()
{
    std::cout << "===== CHARACTER STATS DEFAULT TEST ====="
        << std::endl;

    CharacterStats stats;

    std::cout << "Expected Health: 100" << std::endl;
    std::cout << "Actual Health: "
        << stats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Expected Stamina: 100" << std::endl;
    std::cout << "Actual Stamina: "
        << stats.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Expected Mana: 100" << std::endl;
    std::cout << "Actual Mana: "
        << stats.GetMana().GetCurrentValue() << std::endl;

    bool correctAttributes =
        stats.GetStrength() == 10.0f
        && stats.GetDexterity() == 10.0f
        && stats.GetIntelligence() == 10.0f
        && stats.GetVitality() == 10.0f
        && stats.GetEndurance() == 10.0f
        && stats.GetWisdom() == 10.0f;

    std::cout << "Correct Default Attributes: "
        << correctAttributes << std::endl;

    std::cout << std::endl;
}

// Overloaded Constructor Test
inline void TestCharacterStatsOverloaded()
{
    std::cout << "===== CHARACTER STATS OVERLOADED TEST ====="
        << std::endl;

    Health health(75.0f, 150.0f, 5.0f);
    Stamina stamina(50.0f, 100.0f, 10.0f);
    Mana mana(100.0f, 200.0f, 15.0f);

    CharacterStats stats(health, stamina, mana);

    std::cout << "Expected Health: 75 / 150" << std::endl;
    std::cout << "Actual Health: "
        << stats.GetHealth().GetCurrentValue() << " / "
        << stats.GetHealth().GetMaxValue() << std::endl;

    std::cout << "Expected Stamina: 50 / 100" << std::endl;
    std::cout << "Actual Stamina: "
        << stats.GetStamina().GetCurrentValue() << " / "
        << stats.GetStamina().GetMaxValue() << std::endl;

    std::cout << "Expected Mana: 100 / 200" << std::endl;
    std::cout << "Actual Mana: "
        << stats.GetMana().GetCurrentValue() << " / "
        << stats.GetMana().GetMaxValue() << std::endl;

    std::cout << std::endl;
}

// Const Correctness Test
inline void TestCharacterStatsConst()
{
    std::cout << "===== CHARACTER STATS CONST TEST ====="
        << std::endl;

    const CharacterStats stats;

    const Health& health = stats.GetHealth();
    const Stamina& stamina = stats.GetStamina();
    const Mana& mana = stats.GetMana();

    std::cout << "Expected Health: 100" << std::endl;
    std::cout << "Actual Health: "
        << health.GetCurrentValue() << std::endl;

    std::cout << "Expected Stamina: 100" << std::endl;
    std::cout << "Actual Stamina: "
        << stamina.GetCurrentValue() << std::endl;

    std::cout << "Expected Mana: 100" << std::endl;
    std::cout << "Actual Mana: "
        << mana.GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Resource Regeneration Test
inline void TestCharacterStatsRegeneration()
{
    std::cout << "===== CHARACTER STATS REGENERATION TEST ====="
        << std::endl;

    Health health(50.0f, 100.0f, 5.0f);
    Stamina stamina(50.0f, 100.0f, 10.0f);
    Mana mana(50.0f, 100.0f, 15.0f);

    CharacterStats stats(health, stamina, mana);

    stats.RegenerateResources();

    std::cout << "Expected Health: 55" << std::endl;
    std::cout << "Actual Health: "
        << stats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Expected Stamina: 60" << std::endl;
    std::cout << "Actual Stamina: "
        << stats.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Expected Mana: 65" << std::endl;
    std::cout << "Actual Mana: "
        << stats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Resource Restoration Test
inline void TestCharacterStatsRestoration()
{
    std::cout << "===== CHARACTER STATS RESTORATION TEST ====="
        << std::endl;

    CharacterStats stats;

    stats.GetHealth().SetCurrentValue(25.0f);
    stats.GetStamina().SetCurrentValue(50.0f);
    stats.GetMana().SetCurrentValue(75.0f);

    stats.RestoreAllResources();

    std::cout << "Expected Health: 100" << std::endl;
    std::cout << "Actual Health: "
        << stats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Expected Stamina: 100" << std::endl;
    std::cout << "Actual Stamina: "
        << stats.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Expected Mana: 100" << std::endl;
    std::cout << "Actual Mana: "
        << stats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Resource and Attribute Modification Test
inline void TestCharacterStatsModification()
{
    std::cout << "===== CHARACTER STATS MODIFICATION TEST ====="
        << std::endl;

    CharacterStats stats;

    stats.GetHealth().ModifyResource(-25.0f);
    stats.GetStamina().ModifyResource(-50.0f);
    stats.GetMana().ModifyResource(-75.0f);

    stats.SetStrength(20.0f);
    stats.SetDexterity(25.0f);
    stats.SetIntelligence(30.0f);
    stats.SetVitality(35.0f);
    stats.SetEndurance(40.0f);
    stats.SetWisdom(45.0f);

    std::cout << "Expected Health: 75" << std::endl;
    std::cout << "Actual Health: "
        << stats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Expected Stamina: 50" << std::endl;
    std::cout << "Actual Stamina: "
        << stats.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Expected Mana: 25" << std::endl;
    std::cout << "Actual Mana: "
        << stats.GetMana().GetCurrentValue() << std::endl;

    bool correctAttributes =
        stats.GetStrength() == 20.0f
        && stats.GetDexterity() == 25.0f
        && stats.GetIntelligence() == 30.0f
        && stats.GetVitality() == 35.0f
        && stats.GetEndurance() == 40.0f
        && stats.GetWisdom() == 45.0f;

    std::cout << "Correct Modified Attributes: "
        << correctAttributes << std::endl;

    stats.SetStrength(-10.0f);

    std::cout << "Expected Clamped Strength: 0" << std::endl;
    std::cout << "Actual Clamped Strength: "
        << stats.GetStrength() << std::endl;

    std::cout << std::endl;
}

// Character Stats Copy Test
inline void TestCharacterStatsCopy()
{
    std::cout << "===== CHARACTER STATS COPY TEST ====="
        << std::endl;

    CharacterStats originalStats;

    originalStats.GetHealth().SetCurrentValue(75.0f);
    originalStats.GetStamina().SetCurrentValue(50.0f);
    originalStats.GetMana().SetCurrentValue(25.0f);
    originalStats.SetStrength(30.0f);

    CharacterStats copiedStats = originalStats;

    bool correctCopy =
        copiedStats.GetHealth().GetCurrentValue() == 75.0f
        && copiedStats.GetStamina().GetCurrentValue() == 50.0f
        && copiedStats.GetMana().GetCurrentValue() == 25.0f
        && copiedStats.GetStrength() == 30.0f;

    std::cout << "Correct Copied Stats: "
        << correctCopy << std::endl;

    std::cout << std::endl;
}

// Character Stats Independence Test
inline void TestCharacterStatsIndependence()
{
    std::cout << "===== CHARACTER STATS INDEPENDENCE TEST ====="
        << std::endl;

    CharacterStats originalStats;
    CharacterStats copiedStats = originalStats;

    copiedStats.GetHealth().ModifyResource(-50.0f);
    copiedStats.SetStrength(25.0f);

    std::cout << "Expected Original Health: 100" << std::endl;
    std::cout << "Actual Original Health: "
        << originalStats.GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << "Expected Copied Health: 50" << std::endl;
    std::cout << "Actual Copied Health: "
        << copiedStats.GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << "Expected Original Strength: 10" << std::endl;
    std::cout << "Actual Original Strength: "
        << originalStats.GetStrength() << std::endl;

    std::cout << "Expected Copied Strength: 25" << std::endl;
    std::cout << "Actual Copied Strength: "
        << copiedStats.GetStrength() << std::endl;

    std::cout << std::endl;
}

// ==================================================
// CHARACTER TESTS
// ==================================================

// Default Constructor Test
inline void TestCharacterDefault()
{
    std::cout << "===== CHARACTER DEFAULT TEST ====="
        << std::endl;

    Character character;

    std::cout << "Expected Name: Default Character"
        << std::endl;

    std::cout << "Actual Name: "
        << character.GetName() << std::endl;

    std::cout << "Expected Health: 100" << std::endl;
    std::cout << "Actual Health: "
        << character.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << "Expected Class: None" << std::endl;
    std::cout << "Actual Class: "
        << character.GetClassName() << std::endl;

    std::cout << std::endl;
}

// Overloaded Constructor Test
inline void TestCharacterOverloaded()
{
    std::cout << "===== CHARACTER OVERLOADED TEST ====="
        << std::endl;

    CharacterStats stats;

    stats.GetHealth().SetCurrentValue(75.0f);
    stats.SetStrength(25.0f);

    Character character("Test Character", stats);

    std::cout << "Expected Name: Test Character" << std::endl;
    std::cout << "Actual Name: "
        << character.GetName() << std::endl;

    std::cout << "Expected Health: 75" << std::endl;
    std::cout << "Actual Health: "
        << character.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << "Expected Strength: 25" << std::endl;
    std::cout << "Actual Strength: "
        << character.GetStats().GetStrength() << std::endl;

    std::cout << std::endl;
}

// Character Modification Test
inline void TestCharacterModification()
{
    std::cout << "===== CHARACTER MODIFICATION TEST ====="
        << std::endl;

    Character character("Original Name");

    character.SetName("Modified Name");

    character.GetStats().GetHealth().ModifyResource(-25.0f);
    character.GetStats().SetStrength(30.0f);

    std::cout << "Expected Name: Modified Name" << std::endl;
    std::cout << "Actual Name: "
        << character.GetName() << std::endl;

    std::cout << "Expected Health: 75" << std::endl;
    std::cout << "Actual Health: "
        << character.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << "Expected Strength: 30" << std::endl;
    std::cout << "Actual Strength: "
        << character.GetStats().GetStrength() << std::endl;

    std::cout << std::endl;
}

// Character Const Correctness Test
inline void TestCharacterConst()
{
    std::cout << "===== CHARACTER CONST TEST ====="
        << std::endl;

    const Character character("Const Character");

    const CharacterStats& stats = character.GetStats();

    std::cout << "Expected Name: Const Character" << std::endl;
    std::cout << "Actual Name: "
        << character.GetName() << std::endl;

    std::cout << "Expected Health: 100" << std::endl;
    std::cout << "Actual Health: "
        << stats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Expected Alive: true" << std::endl;
    std::cout << "Actual Alive: "
        << character.IsAlive() << std::endl;

    std::cout << std::endl;
}

// Character Independence Test
inline void TestCharacterIndependence()
{
    std::cout << "===== CHARACTER INDEPENDENCE TEST ====="
        << std::endl;

    Character firstCharacter("First Character");
    Character secondCharacter("Second Character");

    firstCharacter.GetStats().GetHealth().ModifyResource(-50.0f);
    firstCharacter.GetStats().SetStrength(25.0f);

    std::cout << "Expected First Character Health: 50"
        << std::endl;

    std::cout << "Actual First Character Health: "
        << firstCharacter.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << "Expected Second Character Health: 100"
        << std::endl;

    std::cout << "Actual Second Character Health: "
        << secondCharacter.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << "Expected First Character Strength: 25"
        << std::endl;

    std::cout << "Actual First Character Strength: "
        << firstCharacter.GetStats().GetStrength() << std::endl;

    std::cout << "Expected Second Character Strength: 10"
        << std::endl;

    std::cout << "Actual Second Character Strength: "
        << secondCharacter.GetStats().GetStrength() << std::endl;

    std::cout << std::endl;
}

// Character Status Test
inline void TestCharacterStatus()
{
    std::cout << "===== CHARACTER STATUS TEST ====="
        << std::endl;

    Character character("Test Character");

    std::cout << "Expected Alive: true" << std::endl;
    std::cout << "Actual Alive: "
        << character.IsAlive() << std::endl;

    character.GetStats().GetHealth().SetCurrentValue(0.0f);

    std::cout << "Expected Defeated: true" << std::endl;
    std::cout << "Actual Defeated: "
        << character.IsDefeated() << std::endl;

    character.GetStats().GetHealth().RestoreResource(25.0f);

    std::cout << "Expected Restored Alive: true" << std::endl;
    std::cout << "Actual Restored Alive: "
        << character.IsAlive() << std::endl;

    std::cout << std::endl;
}

// Character Class Assignment Test
inline void TestCharacterClassAssignment()
{
    std::cout << "===== CHARACTER CLASS ASSIGNMENT TEST ====="
        << std::endl;

    Character character("Test Character");

    std::cout << "Expected Default Class: None" << std::endl;
    std::cout << "Actual Default Class: "
        << character.GetClassName() << std::endl;

    character.SetCharacterClass(CharacterClass::Warrior);

    std::cout << "Expected Class: Warrior" << std::endl;
    std::cout << "Actual Class: "
        << character.GetClassName() << std::endl;

    character.SetCharacterClass(CharacterClass::Ranger);

    std::cout << "Expected Class: Ranger" << std::endl;
    std::cout << "Actual Class: "
        << character.GetClassName() << std::endl;

    character.SetCharacterClass(CharacterClass::Mage);

    std::cout << "Expected Class: Mage" << std::endl;
    std::cout << "Actual Class: "
        << character.GetClassName() << std::endl;

    character.SetCharacterClass(CharacterClass::Custom);

    std::cout << "Expected Class: Custom" << std::endl;
    std::cout << "Actual Class: "
        << character.GetClassName() << std::endl;

    character.SetCharacterClass(CharacterClass::None);

    std::cout << "Expected Class: None" << std::endl;
    std::cout << "Actual Class: "
        << character.GetClassName() << std::endl;

    std::cout << std::endl;
}

// ==================================================
// CHARACTER TEMPLATE TESTS
// ==================================================

// Warrior Template Test
inline void TestWarriorTemplate()
{
    std::cout << "===== WARRIOR TEMPLATE TEST ====="
        << std::endl;

    Character character("Warrior");

    CharacterTemplate::ApplyTemplate(
        character, CharacterClass::Warrior);

    const CharacterStats& stats = character.GetStats();

    bool correctClass =
        character.GetCharacterClass() == CharacterClass::Warrior;

    bool correctResources =
        stats.GetHealth().GetMaxValue() == 150.0f
        && stats.GetStamina().GetMaxValue() == 150.0f
        && stats.GetMana().GetMaxValue() == 50.0f;

    bool correctRegeneration =
        stats.GetHealth().GetRegenRate() == 0.0f
        && stats.GetStamina().GetRegenRate() == 10.0f
        && stats.GetMana().GetRegenRate() == 2.0f;

    bool correctAttributes =
        stats.GetStrength() == 20.0f
        && stats.GetDexterity() == 10.0f
        && stats.GetIntelligence() == 5.0f
        && stats.GetVitality() == 15.0f
        && stats.GetEndurance() == 15.0f
        && stats.GetWisdom() == 5.0f;

    bool fullResources =
        stats.GetHealth().IsFull()
        && stats.GetStamina().IsFull()
        && stats.GetMana().IsFull();

    std::cout << "Correct Class: "
        << correctClass << std::endl;

    std::cout << "Correct Resources: "
        << correctResources << std::endl;

    std::cout << "Correct Regeneration: "
        << correctRegeneration << std::endl;

    std::cout << "Correct Attributes: "
        << correctAttributes << std::endl;

    std::cout << "Full Resources: "
        << fullResources << std::endl;

    std::cout << std::endl;
}

// Ranger Template Test
inline void TestRangerTemplate()
{
    std::cout << "===== RANGER TEMPLATE TEST ====="
        << std::endl;

    Character character("Ranger");

    CharacterTemplate::ApplyTemplate(
        character, CharacterClass::Ranger);

    const CharacterStats& stats = character.GetStats();

    bool correctClass =
        character.GetCharacterClass() == CharacterClass::Ranger;

    bool correctResources =
        stats.GetHealth().GetMaxValue() == 100.0f
        && stats.GetStamina().GetMaxValue() == 150.0f
        && stats.GetMana().GetMaxValue() == 75.0f;

    bool correctRegeneration =
        stats.GetHealth().GetRegenRate() == 0.0f
        && stats.GetStamina().GetRegenRate() == 15.0f
        && stats.GetMana().GetRegenRate() == 5.0f;

    bool correctAttributes =
        stats.GetStrength() == 10.0f
        && stats.GetDexterity() == 20.0f
        && stats.GetIntelligence() == 5.0f
        && stats.GetVitality() == 10.0f
        && stats.GetEndurance() == 15.0f
        && stats.GetWisdom() == 10.0f;

    bool fullResources =
        stats.GetHealth().IsFull()
        && stats.GetStamina().IsFull()
        && stats.GetMana().IsFull();

    std::cout << "Correct Class: "
        << correctClass << std::endl;

    std::cout << "Correct Resources: "
        << correctResources << std::endl;

    std::cout << "Correct Regeneration: "
        << correctRegeneration << std::endl;

    std::cout << "Correct Attributes: "
        << correctAttributes << std::endl;

    std::cout << "Full Resources: "
        << fullResources << std::endl;

    std::cout << std::endl;
}

// Mage Template Test
inline void TestMageTemplate()
{
    std::cout << "===== MAGE TEMPLATE TEST ====="
        << std::endl;

    Character character("Mage");

    CharacterTemplate::ApplyTemplate(
        character, CharacterClass::Mage);

    const CharacterStats& stats = character.GetStats();

    bool correctClass =
        character.GetCharacterClass() == CharacterClass::Mage;

    bool correctResources =
        stats.GetHealth().GetMaxValue() == 75.0f
        && stats.GetStamina().GetMaxValue() == 75.0f
        && stats.GetMana().GetMaxValue() == 200.0f;

    bool correctRegeneration =
        stats.GetHealth().GetRegenRate() == 0.0f
        && stats.GetStamina().GetRegenRate() == 5.0f
        && stats.GetMana().GetRegenRate() == 15.0f;

    bool correctAttributes =
        stats.GetStrength() == 5.0f
        && stats.GetDexterity() == 5.0f
        && stats.GetIntelligence() == 20.0f
        && stats.GetVitality() == 5.0f
        && stats.GetEndurance() == 5.0f
        && stats.GetWisdom() == 20.0f;

    bool fullResources =
        stats.GetHealth().IsFull()
        && stats.GetStamina().IsFull()
        && stats.GetMana().IsFull();

    std::cout << "Correct Class: "
        << correctClass << std::endl;

    std::cout << "Correct Resources: "
        << correctResources << std::endl;

    std::cout << "Correct Regeneration: "
        << correctRegeneration << std::endl;

    std::cout << "Correct Attributes: "
        << correctAttributes << std::endl;

    std::cout << "Full Resources: "
        << fullResources << std::endl;

    std::cout << std::endl;
}

// Custom Template Test
inline void TestCustomTemplate()
{
    std::cout << "===== CUSTOM TEMPLATE TEST ====="
        << std::endl;

    Character character("Custom Character");

    character.GetStats().SetStrength(35.0f);
    character.GetStats().SetWisdom(25.0f);
    character.GetStats().GetHealth().SetMaxValue(200.0f);

    CharacterTemplate::ApplyTemplate(
        character, CharacterClass::Custom);

    const CharacterStats& stats = character.GetStats();

    bool correctClass =
        character.GetCharacterClass() == CharacterClass::Custom;

    bool preservedStats =
        stats.GetStrength() == 35.0f
        && stats.GetWisdom() == 25.0f
        && stats.GetHealth().GetMaxValue() == 200.0f;

    std::cout << "Correct Class: "
        << correctClass << std::endl;

    std::cout << "Preserved Stats: "
        << preservedStats << std::endl;

    std::cout << std::endl;
}

// ==================================================
// RANDOM OPPONENT TESTS
// ==================================================

// Random Opponent Generation Test
inline void TestRandomOpponentGeneration()
{
    std::cout << "===== RANDOM OPPONENT GENERATION TEST ====="
        << std::endl;

    const int testCount = 100;

    int warriorCount = 0;
    int rangerCount = 0;
    int mageCount = 0;

    bool validClasses = true;
    bool fullResources = true;
    bool validTemplates = true;
    bool aliveOpponents = true;

    for (int i = 0; i < testCount; i++)
    {
        Character opponent =
            CharacterTemplate::GenerateRandomOpponent();

        const CharacterStats& stats = opponent.GetStats();

        switch (opponent.GetCharacterClass())
        {
        case CharacterClass::Warrior:
            warriorCount++;
            break;

        case CharacterClass::Ranger:
            rangerCount++;
            break;

        case CharacterClass::Mage:
            mageCount++;
            break;

        default:
            validClasses = false;
            break;
        }

        if (!stats.GetHealth().IsFull()
            || !stats.GetStamina().IsFull()
            || !stats.GetMana().IsFull())
        {
            fullResources = false;
        }

        if (!opponent.IsAlive())
        {
            aliveOpponents = false;
        }

        Character expectedOpponent("Expected Opponent");

        CharacterTemplate::ApplyTemplate(
            expectedOpponent, opponent.GetCharacterClass());

        const CharacterStats& expectedStats =
            expectedOpponent.GetStats();

        if (stats.GetHealth().GetMaxValue()
            != expectedStats.GetHealth().GetMaxValue()
            || stats.GetStamina().GetMaxValue()
            != expectedStats.GetStamina().GetMaxValue()
            || stats.GetMana().GetMaxValue()
            != expectedStats.GetMana().GetMaxValue()
            || stats.GetHealth().GetRegenRate()
            != expectedStats.GetHealth().GetRegenRate()
            || stats.GetStamina().GetRegenRate()
            != expectedStats.GetStamina().GetRegenRate()
            || stats.GetMana().GetRegenRate()
            != expectedStats.GetMana().GetRegenRate()
            || stats.GetStrength() != expectedStats.GetStrength()
            || stats.GetDexterity() != expectedStats.GetDexterity()
            || stats.GetIntelligence() != expectedStats.GetIntelligence()
            || stats.GetVitality() != expectedStats.GetVitality()
            || stats.GetEndurance() != expectedStats.GetEndurance()
            || stats.GetWisdom() != expectedStats.GetWisdom())
        {
            validTemplates = false;
        }
    }

    std::cout << "Generated Opponents: "
        << testCount << std::endl;

    std::cout << "Warriors: "
        << warriorCount << std::endl;

    std::cout << "Rangers: "
        << rangerCount << std::endl;

    std::cout << "Mages: "
        << mageCount << std::endl;

    std::cout << "Valid Classes: "
        << validClasses << std::endl;

    std::cout << "Full Resources: "
        << fullResources << std::endl;

    std::cout << "Valid Templates: "
        << validTemplates << std::endl;

    std::cout << "Alive Opponents: "
        << aliveOpponents << std::endl;

    std::cout << std::endl;
}

// ==================================================
// COMBAT SYSTEM TESTS
// ==================================================

// Physical Damage Test
inline void TestPhysicalDamage()
{
    std::cout << "===== PHYSICAL DAMAGE TEST ====="
        << std::endl;

    Character attacker("Attacker");
    Character target("Target");

    attacker.GetStats().SetStrength(20.0f);

    float damage =
        CombatSystem::CalculatePhysicalDamage(attacker);

    float appliedDamage =
        CombatSystem::ApplyDamage(target, damage);

    std::cout << "Expected Damage: 40" << std::endl;
    std::cout << "Calculated Damage: "
        << damage << std::endl;

    std::cout << "Applied Damage: "
        << appliedDamage << std::endl;

    std::cout << "Expected Remaining Health: 60"
        << std::endl;

    std::cout << "Actual Remaining Health: "
        << target.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << std::endl;
}

// Magical Damage Test
inline void TestMagicalDamage()
{
    std::cout << "===== MAGICAL DAMAGE TEST ====="
        << std::endl;

    Character attacker("Attacker");
    Character target("Target");

    attacker.GetStats().SetIntelligence(25.0f);

    float damage =
        CombatSystem::CalculateMagicalDamage(attacker);

    float appliedDamage =
        CombatSystem::ApplyDamage(target, damage);

    std::cout << "Expected Damage: 50" << std::endl;
    std::cout << "Calculated Damage: "
        << damage << std::endl;

    std::cout << "Applied Damage: "
        << appliedDamage << std::endl;

    std::cout << "Expected Remaining Health: 50"
        << std::endl;

    std::cout << "Actual Remaining Health: "
        << target.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << std::endl;
}

// Healing Test
inline void TestHealing()
{
    std::cout << "===== HEALING TEST ====="
        << std::endl;

    Character healer("Healer");

    healer.GetStats().SetWisdom(20.0f);
    healer.GetStats().GetHealth().SetCurrentValue(40.0f);

    float healing =
        CombatSystem::CalculateHealing(healer);

    float appliedHealing =
        CombatSystem::ApplyHealing(healer, healing);

    std::cout << "Expected Healing: 30" << std::endl;
    std::cout << "Calculated Healing: "
        << healing << std::endl;

    std::cout << "Applied Healing: "
        << appliedHealing << std::endl;

    std::cout << "Expected Remaining Health: 70"
        << std::endl;

    std::cout << "Actual Remaining Health: "
        << healer.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << std::endl;
}

// Damage Clamping Test
inline void TestDamageClamping()
{
    std::cout << "===== DAMAGE CLAMPING TEST ====="
        << std::endl;

    Character target("Target");

    target.GetStats().GetHealth().SetCurrentValue(25.0f);

    float appliedDamage =
        CombatSystem::ApplyDamage(target, 100.0f);

    std::cout << "Expected Applied Damage: 25"
        << std::endl;

    std::cout << "Actual Applied Damage: "
        << appliedDamage << std::endl;

    std::cout << "Expected Remaining Health: 0"
        << std::endl;

    std::cout << "Actual Remaining Health: "
        << target.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << "Expected Defeated: true" << std::endl;
    std::cout << "Actual Defeated: "
        << target.IsDefeated() << std::endl;

    std::cout << std::endl;
}

// Healing Clamping Test
inline void TestHealingClamping()
{
    std::cout << "===== HEALING CLAMPING TEST ====="
        << std::endl;

    Character target("Target");

    target.GetStats().GetHealth().SetCurrentValue(80.0f);

    float appliedHealing =
        CombatSystem::ApplyHealing(target, 50.0f);

    std::cout << "Expected Applied Healing: 20"
        << std::endl;

    std::cout << "Actual Applied Healing: "
        << appliedHealing << std::endl;

    std::cout << "Expected Remaining Health: 100"
        << std::endl;

    std::cout << "Actual Remaining Health: "
        << target.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << std::endl;
}

// Invalid Combat Values Test
inline void TestInvalidCombatValues()
{
    std::cout << "===== INVALID COMBAT VALUES TEST ====="
        << std::endl;

    Character character("Test Character");

    character.GetStats().GetHealth().SetCurrentValue(50.0f);

    float negativeDamage =
        CombatSystem::ApplyDamage(character, -25.0f);

    float zeroDamage =
        CombatSystem::ApplyDamage(character, 0.0f);

    float negativeHealing =
        CombatSystem::ApplyHealing(character, -25.0f);

    float zeroHealing =
        CombatSystem::ApplyHealing(character, 0.0f);

    std::cout << "Expected Negative Damage Result: 0"
        << std::endl;

    std::cout << "Actual Negative Damage Result: "
        << negativeDamage << std::endl;

    std::cout << "Expected Zero Damage Result: 0"
        << std::endl;

    std::cout << "Actual Zero Damage Result: "
        << zeroDamage << std::endl;

    std::cout << "Expected Negative Healing Result: 0"
        << std::endl;

    std::cout << "Actual Negative Healing Result: "
        << negativeHealing << std::endl;

    std::cout << "Expected Zero Healing Result: 0"
        << std::endl;

    std::cout << "Actual Zero Healing Result: "
        << zeroHealing << std::endl;

    std::cout << "Expected Remaining Health: 50"
        << std::endl;

    std::cout << "Actual Remaining Health: "
        << character.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << std::endl;
}

// Combat Character Independence Test
inline void TestCombatCharacterIndependence()
{
    std::cout << "===== COMBAT CHARACTER INDEPENDENCE TEST ====="
        << std::endl;

    Character attacker("Attacker");
    Character target("Target");
    Character otherCharacter("Other Character");

    attacker.GetStats().SetStrength(20.0f);

    float damage =
        CombatSystem::CalculatePhysicalDamage(attacker);

    CombatSystem::ApplyDamage(target, damage);

    std::cout << "Expected Attacker Health: 100"
        << std::endl;

    std::cout << "Actual Attacker Health: "
        << attacker.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << "Expected Target Health: 60"
        << std::endl;

    std::cout << "Actual Target Health: "
        << target.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << "Expected Other Character Health: 100"
        << std::endl;

    std::cout << "Actual Other Character Health: "
        << otherCharacter.GetStats().GetHealth().GetCurrentValue()
        << std::endl;

    std::cout << std::endl;
}

// Optional Combat Base Values Test
inline void TestCombatBaseValues()
{
    std::cout << "===== COMBAT BASE VALUES TEST ====="
        << std::endl;

    Character character("Test Character");

    character.GetStats().SetStrength(20.0f);
    character.GetStats().SetIntelligence(25.0f);
    character.GetStats().SetWisdom(20.0f);

    std::cout << "Expected Physical Damage: 55"
        << std::endl;

    std::cout << "Actual Physical Damage: "
        << CombatSystem::CalculatePhysicalDamage(character, 15.0f)
        << std::endl;

    std::cout << "Expected Magical Damage: 65"
        << std::endl;

    std::cout << "Actual Magical Damage: "
        << CombatSystem::CalculateMagicalDamage(character, 15.0f)
        << std::endl;

    std::cout << "Expected Healing: 45"
        << std::endl;

    std::cout << "Actual Healing: "
        << CombatSystem::CalculateHealing(character, 15.0f)
        << std::endl;

    std::cout << std::endl;
}

// Negative Combat Base Values Test
inline void TestNegativeCombatBaseValues()
{
    std::cout << "===== NEGATIVE COMBAT BASE VALUES TEST ====="
        << std::endl;

    Character character("Test Character");

    character.GetStats().SetStrength(20.0f);
    character.GetStats().SetIntelligence(25.0f);
    character.GetStats().SetWisdom(20.0f);

    std::cout << "Expected Physical Damage: 40"
        << std::endl;

    std::cout << "Actual Physical Damage: "
        << CombatSystem::CalculatePhysicalDamage(character, -15.0f)
        << std::endl;

    std::cout << "Expected Magical Damage: 50"
        << std::endl;

    std::cout << "Actual Magical Damage: "
        << CombatSystem::CalculateMagicalDamage(character, -15.0f)
        << std::endl;

    std::cout << "Expected Healing: 30"
        << std::endl;

    std::cout << "Actual Healing: "
        << CombatSystem::CalculateHealing(character, -15.0f)
        << std::endl;

    std::cout << std::endl;
}

// ==================================================
// COMBAT AI TESTS
// ==================================================

// AI Action Selection Test
inline void TestCombatAIActionSelection()
{
    std::cout << "===== COMBAT AI ACTION SELECTION TEST ====="
        << std::endl;

    Character character("AI Character");

    CharacterTemplate::ApplyTemplate(
        character, CharacterClass::Warrior);

    character.GetStats().GetHealth().SetCurrentValue(100.0f);

    const int testCount = 100;

    bool validActions = true;

    for (int i = 0; i < testCount; i++)
    {
        CombatAction action =
            CombatAI::SelectAction(character);

        if (action != CombatAction::PhysicalAttack
            && action != CombatAction::MagicalAttack
            && action != CombatAction::Heal)
        {
            validActions = false;
        }
    }

    std::cout << "Actions Tested: "
        << testCount << std::endl;

    std::cout << "Valid Actions: "
        << validActions << std::endl;

    std::cout << std::endl;
}

// AI Full Health Test
inline void TestCombatAIFullHealth()
{
    std::cout << "===== COMBAT AI FULL HEALTH TEST ====="
        << std::endl;

    Character character("AI Character");

    CharacterTemplate::ApplyTemplate(
        character, CharacterClass::Mage);

    const int testCount = 100;

    bool validActions = true;
    bool preventedHealing = true;

    for (int i = 0; i < testCount; i++)
    {
        CombatAction action =
            CombatAI::SelectAction(character);

        if (action == CombatAction::Heal)
        {
            preventedHealing = false;
        }

        if (action != CombatAction::PhysicalAttack
            && action != CombatAction::MagicalAttack)
        {
            validActions = false;
        }
    }

    std::cout << "Actions Tested: "
        << testCount << std::endl;

    std::cout << "Valid Actions: "
        << validActions << std::endl;

    std::cout << "Prevented Healing at Full Health: "
        << preventedHealing << std::endl;

    std::cout << std::endl;
}

// AI Defeated Character Test
inline void TestCombatAIDefeated()
{
    std::cout << "===== COMBAT AI DEFEATED TEST ====="
        << std::endl;

    Character character("Defeated Character");

    character.GetStats().GetHealth().SetCurrentValue(0.0f);

    CombatAction action =
        CombatAI::SelectAction(character);

    bool preventedAction =
        action == CombatAction::PassTurn;

    std::cout << "Character Defeated: "
        << character.IsDefeated() << std::endl;

    std::cout << "Prevented Combat Action: "
        << preventedAction << std::endl;

    std::cout << std::endl;
}

// AI Action Probability Test
inline void TestCombatAIProbabilities()
{
    std::cout << "===== COMBAT AI PROBABILITY TEST ====="
        << std::endl;

    const int testCount = 1000;

    const CharacterClass classes[] =
    {
        CharacterClass::Warrior,
        CharacterClass::Ranger,
        CharacterClass::Mage
    };

    const float healthPercentages[] =
    {
        1.0f,
        0.75f,
        0.50f,
        0.25f
    };

    for (CharacterClass characterClass : classes)
    {
        Character character("AI Character");

        CharacterTemplate::ApplyTemplate(
            character, characterClass);

        Health& health = character.GetStats().GetHealth();

        std::cout << "Class: "
            << character.GetClassName() << std::endl;

        for (float healthPercentage : healthPercentages)
        {
            health.SetCurrentValue(
                health.GetMaxValue() * healthPercentage);

            int physicalCount = 0;
            int magicalCount = 0;
            int healingCount = 0;
            int otherCount = 0;

            for (int i = 0; i < testCount; i++)
            {
                CombatAction action =
                    CombatAI::SelectAction(character);

                switch (action)
                {
                case CombatAction::PhysicalAttack:
                    physicalCount++;
                    break;

                case CombatAction::MagicalAttack:
                    magicalCount++;
                    break;

                case CombatAction::Heal:
                    healingCount++;
                    break;

                default:
                    otherCount++;
                    break;
                }
            }

            std::cout << std::endl;

            std::cout << "Health: "
                << healthPercentage * 100.0f
                << "%" << std::endl;

            std::cout << "Physical Attacks: "
                << physicalCount << std::endl;

            std::cout << "Magical Attacks: "
                << magicalCount << std::endl;

            std::cout << "Healing Actions: "
                << healingCount << std::endl;

            std::cout << "Other Actions: "
                << otherCount << std::endl;
        }

        std::cout << std::endl;
    }
}

// ==================================================
// RUN ALL TESTS
// ==================================================

inline void RunAllTests()
{
    std::cout << std::boolalpha;

    std::cout << "=================================="
        << std::endl;

    std::cout << "    COMBAT FORGE SYSTEM TESTS"
        << std::endl;

    std::cout << "=================================="
        << std::endl;

    std::cout << std::endl;

    // Character Stats Tests
    TestCharacterStatsDefault();
    TestCharacterStatsOverloaded();
    TestCharacterStatsConst();
    TestCharacterStatsRegeneration();
    TestCharacterStatsRestoration();
    TestCharacterStatsModification();
    TestCharacterStatsCopy();
    TestCharacterStatsIndependence();

    // Character Tests
    TestCharacterDefault();
    TestCharacterOverloaded();
    TestCharacterModification();
    TestCharacterConst();
    TestCharacterIndependence();
    TestCharacterStatus();
    TestCharacterClassAssignment();

    // Character Template Tests
    TestWarriorTemplate();
    TestRangerTemplate();
    TestMageTemplate();
    TestCustomTemplate();

    // Random Opponent Tests
    TestRandomOpponentGeneration();

    // Combat System Tests
    TestPhysicalDamage();
    TestMagicalDamage();
    TestHealing();
    TestDamageClamping();
    TestHealingClamping();
    TestInvalidCombatValues();
    TestCombatCharacterIndependence();
    TestCombatBaseValues();
    TestNegativeCombatBaseValues();

    // Combat AI Tests
    TestCombatAIActionSelection();
    TestCombatAIFullHealth();
    TestCombatAIDefeated();
    TestCombatAIProbabilities();

    std::cout << "=================================="
        << std::endl;

    std::cout << "    SYSTEM TESTING COMPLETED"
        << std::endl;

    std::cout << "=================================="
        << std::endl;

    std::cout << "Total Test Functions Executed: 33"
        << std::endl;

    std::cout << std::endl;
}