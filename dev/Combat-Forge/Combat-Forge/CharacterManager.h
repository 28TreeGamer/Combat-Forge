#pragma once

#include <vector>
#include "Character.h"
#include "ConsoleUI.h"
#include "CharacterEditor.h"

// Manages character creation, storage, selection, and removal.
// Stores characters in a vector to maintain the character list.
// Works with ConsoleUI and CharacterEditor to display and edit characters.

class CharacterManager
{
public:
    // Constructor
    CharacterManager(ConsoleUI& consoleUI, CharacterEditor& characterEditor);

    // Character Management
    void CreateCharacter();
    void ViewAllCharacters() const;
    void BrowseCharacters() const;
    void SelectCharacter();
    void RemoveCharacter();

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
};