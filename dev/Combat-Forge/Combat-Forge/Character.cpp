#include <string>
#include "Character.h"
#include "CharacterStats.h"
#include "EnumLibrary.h"

// Represents an individual character within the program.
// Stores the character's name, class, stats, and combat progression.
// Uses CharacterStats to manage resources, attributes, and progression rewards.

//============================================================================================================================================================
//================================ CONSTRUCTORS ==============================================================================================================
//============================================================================================================================================================

Character::Character() :
    name_("Default Character"),
    stats_(),
    characterClass_(CharacterClass::None)
{}

Character::Character(const std::string& name) :
    name_(name),
    stats_(),
    characterClass_(CharacterClass::None)
{}

Character::Character(const std::string& name, const CharacterStats& stats) :
    name_(name),
    stats_(stats),
    characterClass_(CharacterClass::None)
{}

Character::Character(const std::string& name, CharacterClass characterClass) :
    name_(name),
    stats_(),
    characterClass_(characterClass)
{}

//============================================================================================================================================================
//============================ CHARACTER MANAGEMENT ==========================================================================================================
//============================================================================================================================================================

// Getters
const std::string& Character::GetName() const { return name_; }
CharacterStats& Character::GetStats() { return stats_; }
const CharacterStats& Character::GetStats() const { return stats_; }
CharacterClass Character::GetCharacterClass() const { return characterClass_; }
std::string Character::GetCharacterClassName() const
{
    switch (characterClass_)
    {
    case CharacterClass::Custom:
        return "Custom";

    case CharacterClass::Warrior:
        return "Warrior";

    case CharacterClass::Ranger:
        return "Ranger";

    case CharacterClass::Mage:
        return "Mage";

    case CharacterClass::None:
    default:
        return "None";
    }
}

// Setters
void Character::SetName(const std::string& name) { name_ = name; }
void Character::SetCharacterClass(CharacterClass characterClass)
{
    characterClass_ = characterClass;
}

// Restores progression without applying stat bonuses.
void Character::SetProgression(int level, int wins, int losses)
{
    level_ = level;
    wins_ = wins;
    losses_ = losses;
}

// Character Status
bool Character::IsAlive() const { return stats_.GetHealth().IsAlive(); }
bool Character::IsDefeated() const { return stats_.GetHealth().IsDefeated(); }

//============================================================================================================================================================
//============================ CHARACTER PROGRESSION =========================================================================================================
//============================================================================================================================================================

// Progression Getters
int Character::GetLevel() const { return level_; }
int Character::GetWins() const { return wins_; }
int Character::GetLosses() const { return losses_; }
int Character::GetTotalBattles() const { return wins_ + losses_; }

// Calculates the percentage of completed battles won.
float Character::GetWinRate() const
{
    int totalBattles = GetTotalBattles();

    if (totalBattles == 0)
    {
        return 0.0f;
    }

    return static_cast<float>(wins_) / totalBattles * 100.0f;
}

// Records a victory and applies progression rewards.
void Character::RecordWin()
{
    wins_++;

    LevelUp();
    stats_.RestoreVictoryResources();
}

// Records a combat defeat and applies defeat consequences.
void Character::RecordLoss()
{
    losses_++;

    LevelDown();
    stats_.RestoreAllResources();
}

// Increases the character level and applies stat bonuses.
void Character::LevelUp()
{
    level_++;

    stats_.ApplyLevelUp();
    stats_.ApplyClassBonus(characterClass_);
}

// Decreases the character level and removes stat bonuses.
void Character::LevelDown()
{
    if (level_ <= 1)
    {
        return;
    }

    level_--;

    stats_.ApplyLevelDown();
    stats_.RemoveClassBonus(characterClass_);
}