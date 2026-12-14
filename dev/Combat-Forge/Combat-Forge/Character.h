#pragma once

#include <string>
#include "CharacterStats.h"
#include "CharacterClass.h"

// Represents an individual character within the program.
// Stores the character's name, class, stats, and combat progression.
// Uses CharacterStats to manage resources, attributes, and progression rewards.

class Character
{
public:
    // Constructors
    Character();
    Character(const std::string& name);
    Character(const std::string& name, const CharacterStats& stats);
    Character(const std::string& name, CharacterClass characterClass);

    // Getters
    const std::string& GetName() const;
    CharacterStats& GetStats();
    const CharacterStats& GetStats() const;
    CharacterClass GetCharacterClass() const;
    std::string GetCharacterClassName() const;

    // Progression Getters
    int GetLevel() const;
    int GetWins() const;
    int GetLosses() const;
    int GetTotalBattles() const;
    float GetWinRate() const;

    // Setters
    void SetName(const std::string& name);
    void SetCharacterClass(CharacterClass characterClass);
    void SetProgression(int level, int wins, int losses);

    // Character Status
    bool IsAlive() const;
    bool IsDefeated() const;

    // Character Progression
    void RecordWin();
    void RecordLoss();
    void LevelUp();
    void LevelDown();
    

private:
    // Character Fields
    std::string name_;
    CharacterStats stats_;
    CharacterClass characterClass_;

    // Progression Fields
    int level_ = 1;
    int wins_ = 0;
    int losses_ = 0;
};