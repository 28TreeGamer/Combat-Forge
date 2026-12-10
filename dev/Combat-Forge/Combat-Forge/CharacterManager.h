#pragma once

#include <vector>
#include "Character.h"
#include "ConsoleUI.h"
#include "CharacterEditor.h"

// Declares the CharacterManager class, its functions, and fields.
// The CharacterManager class is responsible for creating, storing, viewing, selecting, and removing characters.
// All characters created by the user are stored in a vector owned by this class.
// The class uses CharacterTemplate Class to assign character classes and their predefined starting statistics.
// When a character needs to be edited, the class passes that character by reference to CharacterEditor Class.
// The class uses ConsoleUI Class to display menus and character information and Utilities Class to receive and validate user input.
// The class also provides other classes with access to stored characters when needed.
// Its main purpose is to keep character storage and management in one place without requiring other classes to maintain their own character collections.

class CharacterManager
{
public:
    // Constructor
    CharacterManager(ConsoleUI& consoleUI, CharacterEditor& characterEditor);

    // Character Management
    void CreateCharacter();
    void ViewAllCharacters() const;
    void SelectCharacter();
    void RemoveCharacter();

    // Getters
    std::vector<Character>& GetCharacters() { return characters_; }
    const std::vector<Character>& GetCharacters() const { return characters_; }
    Character* GetCharacter(int index);
    const Character* GetCharacter(int index) const;

private:
    // Character Management
    void SelectCharacterClass(Character& character);
    void CharacterMenu(Character& character);

    // Fields
    ConsoleUI& consoleUI_;
    CharacterEditor& characterEditor_;
    std::vector<Character> characters_;
};