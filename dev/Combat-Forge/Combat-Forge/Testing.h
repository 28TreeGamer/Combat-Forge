#pragma once
#include <iostream>
#include "CharacterStats.h"

// Test funtions were generated with AI assistance.
// This is a temp file and will be replaced or removed latter

// ==================================================
// CharacterStats Tests
// ==================================================

// Default Constructor Test
inline void TestCharacterStatsDefault()
{
    std::cout << "===== Default CharacterStats Test ====="
        << std::endl;

    CharacterStats characterStats;

    std::cout << "Is Alive: "
        << characterStats.GetHealth().IsAlive() << std::endl;

    std::cout << "Is Exhausted: "
        << characterStats.GetStamina().IsExhausted() << std::endl;

    std::cout << "Is Depleted: "
        << characterStats.GetMana().IsDepleted() << std::endl;

    std::cout << std::endl;
}

// Overloaded Constructor Test
inline void TestCharacterStatsOverloaded()
{
    std::cout << "===== Overloaded CharacterStats Test ====="
        << std::endl;

    Health health(100.0f, 100.0f, 0.0f);
    Stamina stamina(0.0f, 100.0f, 5.0f);
    Mana mana(50.0f, 100.0f, 2.0f);

    CharacterStats characterStats(health, stamina, mana);

    std::cout << "Is Alive: "
        << characterStats.GetHealth().IsAlive() << std::endl;

    std::cout << "Is Exhausted: "
        << characterStats.GetStamina().IsExhausted() << std::endl;

    std::cout << "Is Depleted: "
        << characterStats.GetMana().IsDepleted() << std::endl;

    std::cout << std::endl;
}

// Const Resource Getter Test
inline void TestCharacterStatsConst()
{
    std::cout << "===== Const CharacterStats Test ====="
        << std::endl;

    Health health(0.0f, 100.0f, 0.0f);
    Stamina stamina(50.0f, 100.0f, 5.0f);
    Mana mana(0.0f, 100.0f, 2.0f);

    const CharacterStats characterStats(health, stamina, mana);

    std::cout << "Is Defeated: "
        << characterStats.GetHealth().IsDefeated() << std::endl;

    std::cout << "Is Exhausted: "
        << characterStats.GetStamina().IsExhausted() << std::endl;

    std::cout << "Is Depleted: "
        << characterStats.GetMana().IsDepleted() << std::endl;

    std::cout << std::endl;
}

// Resource Regeneration Test
inline void TestCharacterStatsRegeneration()
{
    std::cout << "===== CharacterStats Regeneration Test ====="
        << std::endl;

    Health health(50.0f, 100.0f, 0.0f);
    Stamina stamina(40.0f, 100.0f, 5.0f);
    Mana mana(85.0f, 100.0f, 10.0f);

    CharacterStats characterStats(health, stamina, mana);

    // Display Initial Resources
    std::cout << "Before Regeneration:" << std::endl;

    std::cout << "Health: "
        << characterStats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Stamina: "
        << characterStats.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Mana: "
        << characterStats.GetMana().GetCurrentValue() << std::endl;

    // Trigger First Regeneration
    characterStats.RegenerateResources();

    std::cout << std::endl;
    std::cout << "After First Regeneration:" << std::endl;

    std::cout << "Health: "
        << characterStats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Stamina: "
        << characterStats.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Mana: "
        << characterStats.GetMana().GetCurrentValue() << std::endl;

    // Trigger Second Regeneration
    characterStats.RegenerateResources();

    std::cout << std::endl;
    std::cout << "After Second Regeneration:" << std::endl;

    std::cout << "Health: "
        << characterStats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Stamina: "
        << characterStats.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Mana: "
        << characterStats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Resource Restoration Test
inline void TestCharacterStatsRestoration()
{
    std::cout << "===== CharacterStats Restoration Test ====="
        << std::endl;

    Health health(25.0f, 100.0f, 0.0f);
    Stamina stamina(10.0f, 75.0f, 5.0f);
    Mana mana(15.0f, 50.0f, 10.0f);

    CharacterStats characterStats(health, stamina, mana);

    // Display Initial Resources
    std::cout << "Before Restoration:" << std::endl;

    std::cout << "Health: "
        << characterStats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Stamina: "
        << characterStats.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Mana: "
        << characterStats.GetMana().GetCurrentValue() << std::endl;

    // Restore All Resources
    characterStats.RestoreAllResources();

    std::cout << std::endl;
    std::cout << "After Restoration:" << std::endl;

    std::cout << "Health: "
        << characterStats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Stamina: "
        << characterStats.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Mana: "
        << characterStats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;

    // Verify Resources Are Full
    std::cout << "Health Full: "
        << characterStats.GetHealth().IsFull() << std::endl;

    std::cout << "Stamina Full: "
        << characterStats.GetStamina().IsFull() << std::endl;

    std::cout << "Mana Full: "
        << characterStats.GetMana().IsFull() << std::endl;

    std::cout << std::endl;
}

// Resource Modification Test
inline void TestCharacterStatsModification()
{
    std::cout << "===== CharacterStats Modification Test ====="
        << std::endl;

    Health health(100.0f, 100.0f, 0.0f);
    Stamina stamina(100.0f, 100.0f, 5.0f);
    Mana mana(100.0f, 100.0f, 10.0f);

    CharacterStats characterStats(health, stamina, mana);

    // Modify Stored Resources
    characterStats.GetHealth().ModifyResource(-25.0f);
    characterStats.GetStamina().ConsumeResource(30.0f);
    characterStats.GetMana().ConsumeResource(40.0f);

    // Display Modified Resources
    std::cout << "Health: "
        << characterStats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Stamina: "
        << characterStats.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Mana: "
        << characterStats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Resource Copy Test
inline void TestCharacterStatsCopy()
{
    std::cout << "===== CharacterStats Copy Test ====="
        << std::endl;

    Health health(80.0f, 150.0f, 5.0f);
    Stamina stamina(60.0f, 120.0f, 10.0f);
    Mana mana(40.0f, 80.0f, 15.0f);

    CharacterStats characterStats(health, stamina, mana);

    // Modify Original Resources
    health.SetCurrentValue(20.0f);
    stamina.SetCurrentValue(10.0f);
    mana.SetCurrentValue(5.0f);

    // Display Original Resources
    std::cout << "Original Health: "
        << health.GetCurrentValue() << std::endl;

    std::cout << "Original Stamina: "
        << stamina.GetCurrentValue() << std::endl;

    std::cout << "Original Mana: "
        << mana.GetCurrentValue() << std::endl;

    std::cout << std::endl;

    // Display Stored Resources
    std::cout << "Stored Health: "
        << characterStats.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Stored Stamina: "
        << characterStats.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Stored Mana: "
        << characterStats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;

    // Verify Maximum Values
    std::cout << "Health Max: "
        << characterStats.GetHealth().GetMaxValue() << std::endl;

    std::cout << "Stamina Max: "
        << characterStats.GetStamina().GetMaxValue() << std::endl;

    std::cout << "Mana Max: "
        << characterStats.GetMana().GetMaxValue() << std::endl;

    std::cout << std::endl;

    // Verify Regeneration Rates
    std::cout << "Health Regen: "
        << characterStats.GetHealth().GetRegenRate() << std::endl;

    std::cout << "Stamina Regen: "
        << characterStats.GetStamina().GetRegenRate() << std::endl;

    std::cout << "Mana Regen: "
        << characterStats.GetMana().GetRegenRate() << std::endl;

    std::cout << std::endl;
}

// Resource Independence Test
inline void TestCharacterStatsIndependence()
{
    std::cout << "===== CharacterStats Independence Test ====="
        << std::endl;

    Health health(100.0f, 100.0f, 0.0f);
    Stamina stamina(100.0f, 100.0f, 5.0f);
    Mana mana(100.0f, 100.0f, 10.0f);

    CharacterStats characterOne(health, stamina, mana);
    CharacterStats characterTwo(health, stamina, mana);

    // Modify Character One Resources
    characterOne.GetHealth().ModifyResource(-50.0f);
    characterOne.GetStamina().ConsumeResource(25.0f);
    characterOne.GetMana().ConsumeResource(75.0f);

    // Display Character One Resources
    std::cout << "Character One:" << std::endl;

    std::cout << "Health: "
        << characterOne.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Stamina: "
        << characterOne.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Mana: "
        << characterOne.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;

    // Display Character Two Resources
    std::cout << "Character Two:" << std::endl;

    std::cout << "Health: "
        << characterTwo.GetHealth().GetCurrentValue() << std::endl;

    std::cout << "Stamina: "
        << characterTwo.GetStamina().GetCurrentValue() << std::endl;

    std::cout << "Mana: "
        << characterTwo.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// ==================================================
// Run All Tests
// ==================================================

inline void RunAllTests()
{
    std::cout << std::boolalpha;

    // CharacterStats Tests
    TestCharacterStatsDefault();
    TestCharacterStatsOverloaded();
    TestCharacterStatsConst();
    TestCharacterStatsRegeneration();
    TestCharacterStatsRestoration();
    TestCharacterStatsModification();
    TestCharacterStatsCopy();
    TestCharacterStatsIndependence();
}
