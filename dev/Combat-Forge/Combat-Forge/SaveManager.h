#pragma once

#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <filesystem>
#include <system_error>
#include "Character.h"
#include "CharacterStats.h"
#include "Health.h"
#include "Stamina.h"
#include "Mana.h"
#include "EnumLibrary.h"
#include "ConsoleColor.h"

// Handles saving, loading, and deleting character data.
// Preserves character information, stats, resources, and progression between program sessions.

class SaveManager
{
public:
    // Constructor
    SaveManager()
    {}

    // Saves all characters and their associated data.
    bool SaveCharacters(const std::vector<Character>& characters) const
    {
        // Open Save File
        std::ofstream saveFile(saveFileName_);

        if (!saveFile.is_open())
        {
            ConsoleColor::Print("\nUnable to save character data.\n", ConsoleColor::Color::Red);
            return false;
        }

        // Preserve Floating-Point Precision
        saveFile << std::setprecision(std::numeric_limits<float>::max_digits10);

        // Save Character Data
        for (const Character& character : characters)
        {
            const CharacterStats& stats = character.GetStats();
            const Health& health = stats.GetHealth();
            const Stamina& stamina = stats.GetStamina();
            const Mana& mana = stats.GetMana();

            // Character Information
            saveFile << std::quoted(character.GetName()) << " " << static_cast<int>(character.GetCharacterClass()) << " " << character.GetLevel() << " " << character.GetWins() << " " << character.GetLosses() << " ";
            saveFile << health.GetCurrentValue() << " " << health.GetMaxValue() << " " << health.GetRegenRate() << " ";     // Health
            saveFile << stamina.GetCurrentValue() << " " << stamina.GetMaxValue() << " " << stamina.GetRegenRate() << " ";  // Stamina
            saveFile << mana.GetCurrentValue() << " " << mana.GetMaxValue() << " " << mana.GetRegenRate() << " ";           // Mana
            saveFile << stats.GetStrength() << " " << stats.GetDexterity() << " " << stats.GetIntelligence() << " " << stats.GetVitality() << " " << stats.GetEndurance() << " " << stats.GetWisdom() << "\n"; // Attributes
        }

        // Close Save File
        saveFile.close();

        // Check File Writing
        if (saveFile.fail())
        {
            ConsoleColor::Print("\nUnable to save character data.\n", ConsoleColor::Color::Red);
            return false;
        }

        return true;
    }

    // Loads saved character data and reconstructs the character list.
    bool LoadCharacters(std::vector<Character>& characters) const
    {
        // Check Save File Availability
        std::error_code error;
        bool fileExists = std::filesystem::exists(saveFileName_, error);

        if (error)
        {
            ConsoleColor::Print("\nUnable to load character data.\n", ConsoleColor::Color::Red);
            return false;
        }

        // Create Missing Save File
        if (!fileExists)
        {
            std::vector<Character> emptyCharacters;

            if (!SaveCharacters(emptyCharacters))
            {
                return false;
            }
        }

        // Open Save File
        std::ifstream saveFile(saveFileName_);

        if (!saveFile.is_open())
        {
            ConsoleColor::Print("\nUnable to load character data.\n", ConsoleColor::Color::Red);
            return false;
        }

        std::vector<Character> loadedCharacters;
        std::string line;

        // Load Character Data
        while (std::getline(saveFile, line))
        {
            std::istringstream characterData(line);

            // Character Information
            std::string name;
            int characterClass;
            int level;
            int wins;
            int losses;

            // Health
            float currentHealth;
            float maxHealth;
            float healthRegen;

            // Stamina
            float currentStamina;
            float maxStamina;
            float staminaRegen;

            // Mana
            float currentMana;
            float maxMana;
            float manaRegen;

            // Attributes
            float strength;
            float dexterity;
            float intelligence;
            float vitality;
            float endurance;
            float wisdom;

            // Read Saved Values
            if (!(characterData >> std::quoted(name)
                >> characterClass
                >> level
                >> wins
                >> losses
                >> currentHealth
                >> maxHealth
                >> healthRegen
                >> currentStamina
                >> maxStamina
                >> staminaRegen
                >> currentMana
                >> maxMana
                >> manaRegen
                >> strength
                >> dexterity
                >> intelligence
                >> vitality
                >> endurance
                >> wisdom))
            {
                ConsoleColor::Print("\nUnable to load character data.\n", ConsoleColor::Color::Red);
                return false;
            }

            // Reconstruct Resources
            Health health(currentHealth, maxHealth, healthRegen);
            Stamina stamina(currentStamina, maxStamina, staminaRegen);
            Mana mana(currentMana, maxMana, manaRegen);

            // Reconstruct Character Stats
            CharacterStats stats(health, stamina, mana, strength, dexterity, intelligence, vitality, endurance, wisdom);

            // Reconstruct Character
            Character character(name, stats);
            character.SetCharacterClass(static_cast<CharacterClass>(characterClass));
            character.SetProgression(level, wins, losses);

            // Store Loaded Character
            loadedCharacters.push_back(character);
        }

        // Check File Reading
        if (saveFile.bad() || !saveFile.eof())
        {
            ConsoleColor::Print("\nUnable to load character data.\n", ConsoleColor::Color::Red);
            return false;
        }

        // Close Save File
        saveFile.close();

        // Update Character List
        characters = loadedCharacters;

        return true;
    }

    // Deletes the character save file.
    bool DeleteSaveFile() const
    {
        std::error_code error;

        // Delete Save File
        std::filesystem::remove(saveFileName_, error);

        if (error)
        {
            ConsoleColor::Print("\nUnable to delete the save file.\n", ConsoleColor::Color::Red);
            return false;
        }

        return true;
    }

private:
    // Fields
    const std::string saveFileName_ = "CombatForgeSave.txt";
};