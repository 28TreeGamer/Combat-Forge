#pragma once
#include <iostream>
#include "CharacterStats.h"
#include "Character.h"

// Test funtions were generated with AI assistance. 
// All the test were reviewd and exectured by me
// This is a temp file and will be replaced or removed latter

// ==================================================
// Character Stats Tests
// ==================================================

// Default Constructor Test
inline void TestCharacterStatsDefault()
{
    std::cout << "Default Character Stats Test" << std::endl;

    CharacterStats stats;

    std::cout << "Is Alive: " << stats.GetHealth().IsAlive() << std::endl;
    std::cout << "Is Exhausted: " << stats.GetStamina().IsExhausted() << std::endl;
    std::cout << "Is Depleted: " << stats.GetMana().IsDepleted() << std::endl;

    std::cout << std::endl;
}

// Overloaded Constructor Test
inline void TestCharacterStatsOverloaded()
{
    std::cout << "Overloaded Character Stats Test" << std::endl;

    Health health(100.0f, 100.0f, 0.0f);
    Stamina stamina(0.0f, 100.0f, 5.0f);
    Mana mana(50.0f, 100.0f, 2.0f);

    CharacterStats stats(health, stamina, mana);

    std::cout << "Is Alive: " << stats.GetHealth().IsAlive() << std::endl;
    std::cout << "Is Exhausted: " << stats.GetStamina().IsExhausted() << std::endl;
    std::cout << "Is Depleted: " << stats.GetMana().IsDepleted() << std::endl;

    std::cout << std::endl;
}

// Const Character Stats Test
inline void TestCharacterStatsConst()
{
    std::cout << "Const Character Stats Test" << std::endl;

    Health health(0.0f, 100.0f, 0.0f);
    Stamina stamina(50.0f, 100.0f, 5.0f);
    Mana mana(0.0f, 100.0f, 2.0f);

    const CharacterStats stats(health, stamina, mana);

    std::cout << "Is Defeated: " << stats.GetHealth().IsDefeated() << std::endl;
    std::cout << "Is Exhausted: " << stats.GetStamina().IsExhausted() << std::endl;
    std::cout << "Is Depleted: " << stats.GetMana().IsDepleted() << std::endl;

    std::cout << std::endl;
}

// Resource Regeneration Test
inline void TestCharacterStatsRegeneration()
{
    std::cout << "Character Stats Regeneration Test" << std::endl;

    Health health(50.0f, 100.0f, 0.0f);
    Stamina stamina(40.0f, 100.0f, 5.0f);
    Mana mana(85.0f, 100.0f, 10.0f);

    CharacterStats stats(health, stamina, mana);

    std::cout << "Before Regeneration:" << std::endl;
    std::cout << "Health: " << stats.GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << stats.GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << stats.GetMana().GetCurrentValue() << std::endl;

    stats.RegenerateResources();

    std::cout << std::endl;
    std::cout << "After First Regeneration:" << std::endl;
    std::cout << "Health: " << stats.GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << stats.GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << stats.GetMana().GetCurrentValue() << std::endl;

    stats.RegenerateResources();

    std::cout << std::endl;
    std::cout << "After Second Regeneration:" << std::endl;
    std::cout << "Health: " << stats.GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << stats.GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << stats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Resource Restoration Test
inline void TestCharacterStatsRestoration()
{
    std::cout << "Character Stats Restoration Test" << std::endl;

    Health health(25.0f, 100.0f, 0.0f);
    Stamina stamina(10.0f, 75.0f, 5.0f);
    Mana mana(15.0f, 50.0f, 10.0f);

    CharacterStats stats(health, stamina, mana);

    std::cout << "Before Restoration:" << std::endl;
    std::cout << "Health: " << stats.GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << stats.GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << stats.GetMana().GetCurrentValue() << std::endl;

    stats.RestoreAllResources();

    std::cout << std::endl;
    std::cout << "After Restoration:" << std::endl;
    std::cout << "Health: " << stats.GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << stats.GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << stats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
    std::cout << "Health Full: " << stats.GetHealth().IsFull() << std::endl;
    std::cout << "Stamina Full: " << stats.GetStamina().IsFull() << std::endl;
    std::cout << "Mana Full: " << stats.GetMana().IsFull() << std::endl;

    std::cout << std::endl;
}

// Resource Modification Test
inline void TestCharacterStatsModification()
{
    std::cout << "Character Stats Modification Test" << std::endl;

    Health health(100.0f, 100.0f, 0.0f);
    Stamina stamina(100.0f, 100.0f, 5.0f);
    Mana mana(100.0f, 100.0f, 10.0f);

    CharacterStats stats(health, stamina, mana);

    stats.GetHealth().ModifyResource(-25.0f);
    stats.GetStamina().ConsumeResource(30.0f);
    stats.GetMana().ConsumeResource(40.0f);

    std::cout << "Health: " << stats.GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << stats.GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << stats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Resource Copy Test
inline void TestCharacterStatsCopy()
{
    std::cout << "Character Stats Copy Test" << std::endl;

    Health health(80.0f, 150.0f, 5.0f);
    Stamina stamina(60.0f, 120.0f, 10.0f);
    Mana mana(40.0f, 80.0f, 15.0f);

    CharacterStats stats(health, stamina, mana);

    health.SetCurrentValue(20.0f);
    stamina.SetCurrentValue(10.0f);
    mana.SetCurrentValue(5.0f);

    std::cout << "Original Resources:" << std::endl;
    std::cout << "Health: " << health.GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << stamina.GetCurrentValue() << std::endl;
    std::cout << "Mana: " << mana.GetCurrentValue() << std::endl;

    std::cout << std::endl;
    std::cout << "Stored Resources:" << std::endl;
    std::cout << "Health: " << stats.GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << stats.GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << stats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
    std::cout << "Stored Maximum Values:" << std::endl;
    std::cout << "Health: " << stats.GetHealth().GetMaxValue() << std::endl;
    std::cout << "Stamina: " << stats.GetStamina().GetMaxValue() << std::endl;
    std::cout << "Mana: " << stats.GetMana().GetMaxValue() << std::endl;

    std::cout << std::endl;
    std::cout << "Stored Regeneration Rates:" << std::endl;
    std::cout << "Health: " << stats.GetHealth().GetRegenRate() << std::endl;
    std::cout << "Stamina: " << stats.GetStamina().GetRegenRate() << std::endl;
    std::cout << "Mana: " << stats.GetMana().GetRegenRate() << std::endl;

    std::cout << std::endl;
}

// Character Stats Independence Test
inline void TestCharacterStatsIndependence()
{
    std::cout << "Character Stats Independence Test" << std::endl;

    Health health(100.0f, 100.0f, 0.0f);
    Stamina stamina(100.0f, 100.0f, 5.0f);
    Mana mana(100.0f, 100.0f, 10.0f);

    CharacterStats firstStats(health, stamina, mana);
    CharacterStats secondStats(health, stamina, mana);

    firstStats.GetHealth().ModifyResource(-50.0f);
    firstStats.GetStamina().ConsumeResource(25.0f);
    firstStats.GetMana().ConsumeResource(75.0f);

    std::cout << "First Character Stats:" << std::endl;
    std::cout << "Health: " << firstStats.GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << firstStats.GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << firstStats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
    std::cout << "Second Character Stats:" << std::endl;
    std::cout << "Health: " << secondStats.GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << secondStats.GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << secondStats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// ==================================================
// Character Tests
// ==================================================

// Default Character Test
inline void TestCharacterDefault()
{
    std::cout << "Default Character Test" << std::endl;

    Character character;

    std::cout << "Name: " << character.GetName() << std::endl;
    std::cout << "Health: " << character.GetStats().GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << character.GetStats().GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << character.GetStats().GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Overloaded Character Test
inline void TestCharacterOverloaded()
{
    std::cout << "Overloaded Character Test" << std::endl;

    Health health(80.0f, 150.0f, 0.0f);
    Stamina stamina(60.0f, 120.0f, 5.0f);
    Mana mana(40.0f, 80.0f, 10.0f);

    CharacterStats stats(health, stamina, mana);
    Character character("Warrior", stats);

    std::cout << "Name: " << character.GetName() << std::endl;
    std::cout << "Health: " << character.GetStats().GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << character.GetStats().GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << character.GetStats().GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Character Modification Test
inline void TestCharacterModification()
{
    std::cout << "Character Modification Test" << std::endl;

    Character character("Warrior");

    character.SetName("Knight");

    character.GetStats().GetHealth().ModifyResource(-25.0f);
    character.GetStats().GetStamina().ConsumeResource(30.0f);
    character.GetStats().GetMana().SetCurrentValue(40.0f);
    character.GetStats().GetMana().RestoreResource(10.0f);

    std::cout << "Name: " << character.GetName() << std::endl;
    std::cout << "Health: " << character.GetStats().GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << character.GetStats().GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << character.GetStats().GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Const Character Test
inline void TestCharacterConst()
{
    std::cout << "Const Character Test" << std::endl;

    const Character character("Mage");

    std::cout << "Name: " << character.GetName() << std::endl;
    std::cout << "Health: " << character.GetStats().GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << character.GetStats().GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << character.GetStats().GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Character Independence Test
inline void TestCharacterIndependence()
{
    std::cout << "Character Independence Test" << std::endl;

    CharacterStats stats;

    Character warrior("Warrior", stats);
    Character mage("Mage", stats);

    warrior.GetStats().GetHealth().ModifyResource(-50.0f);
    warrior.GetStats().GetStamina().ConsumeResource(25.0f);
    warrior.GetStats().GetMana().ConsumeResource(75.0f);

    std::cout << "Warrior Resources:" << std::endl;
    std::cout << "Health: " << warrior.GetStats().GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << warrior.GetStats().GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << warrior.GetStats().GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
    std::cout << "Mage Resources:" << std::endl;
    std::cout << "Health: " << mage.GetStats().GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << mage.GetStats().GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << mage.GetStats().GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
    std::cout << "Original Stats Resources:" << std::endl;
    std::cout << "Health: " << stats.GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Stamina: " << stats.GetStamina().GetCurrentValue() << std::endl;
    std::cout << "Mana: " << stats.GetMana().GetCurrentValue() << std::endl;

    std::cout << std::endl;
}

// Character Status Test
inline void TestCharacterStatus()
{
    std::cout << "Character Status Test" << std::endl;

    Character character("Warrior");

    std::cout << "Initial Status:" << std::endl;
    std::cout << "Health: " << character.GetStats().GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Is Alive: " << character.IsAlive() << std::endl;
    std::cout << "Is Defeated: " << character.IsDefeated() << std::endl;

    character.GetStats().GetHealth().ModifyResource(-50.0f);

    std::cout << std::endl;
    std::cout << "After Taking Damage:" << std::endl;
    std::cout << "Health: " << character.GetStats().GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Is Alive: " << character.IsAlive() << std::endl;
    std::cout << "Is Defeated: " << character.IsDefeated() << std::endl;

    character.GetStats().GetHealth().ModifyResource(-100.0f);

    std::cout << std::endl;
    std::cout << "After Being Defeated:" << std::endl;
    std::cout << "Health: " << character.GetStats().GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Is Alive: " << character.IsAlive() << std::endl;
    std::cout << "Is Defeated: " << character.IsDefeated() << std::endl;

    character.GetStats().RestoreAllResources();

    std::cout << std::endl;
    std::cout << "After Resource Restoration:" << std::endl;
    std::cout << "Health: " << character.GetStats().GetHealth().GetCurrentValue() << std::endl;
    std::cout << "Is Alive: " << character.IsAlive() << std::endl;
    std::cout << "Is Defeated: " << character.IsDefeated() << std::endl;

    std::cout << std::endl;
}


// ==================================================
// Run All Tests
// ==================================================

inline void RunAllTests()
{
    std::cout << std::boolalpha;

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
}