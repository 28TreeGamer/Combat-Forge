#pragma once

// Provides shared enumerations used throughout the application.
// Defines available character classes and combat actions.

// Character Classes
enum class CharacterClass
{
    None,
    Custom,
    Warrior,
    Ranger,
    Mage
};

// Combat Actions
enum class CombatAction
{
    PhysicalAttack,
    MagicalAttack,
    Heal,
    PassTurn,
    EndCombat
};