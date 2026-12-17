#pragma once

#include <vector>
#include "Character.h"
#include "ConsoleUI.h"
#include "CharacterEditor.h"
#include "SaveManager.h"

// Manages character creation, storage, selection, and removal.
// Works with ConsoleUI and CharacterEditor to display and edit characters.
// Uses SaveManager to preserve character data between program sessions.

class CharacterManager
{
public:
    // Constructor
    CharacterManager(ConsoleUI& consoleUI, CharacterEditor& characterEditor);

    // Character Management
    void CreateCharacter();
    void ViewAllCharacters() const;
    void BrowseCharacters();
    void SelectCharacter();
    void RemoveCharacter();
    void DeleteAllCharacters();

    // Save Management
    bool SaveCharacters() const;
    bool LoadCharacters();

    // Getters
    std::vector<Character>& GetCharacters() { return characters_; }
    const std::vector<Character>& GetCharacters() const { return characters_; }
    Character* GetCharacter(int index);
    const Character* GetCharacter(int index) const;

private:
    // Character Management
    bool SelectCharacterClass(Character& character);
    void CharacterMenu(Character& character);

    // Fields
    ConsoleUI& consoleUI_;
    CharacterEditor& characterEditor_;
    std::vector<Character> characters_;
    SaveManager saveManager_;
};