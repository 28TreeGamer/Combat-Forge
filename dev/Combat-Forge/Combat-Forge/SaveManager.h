#pragma once

#include <string>
#include <vector>
#include "Character.h"

// Handles saving, loading, and deleting character data.
// Preserves character information, stats, resources, and progression between program sessions.

class SaveManager
{
public:
    // Constructor
    SaveManager();

    // Save Management
    bool SaveCharacters(const std::vector<Character>& characters) const;
    bool LoadCharacters(std::vector<Character>& characters) const;
    bool DeleteSaveFile() const;    // Removes save file (used to make testing and debug easier) 

private:
    // Fields
    const std::string saveFileName_ = "CombatForgeSave.txt";
};