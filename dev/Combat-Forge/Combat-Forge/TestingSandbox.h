#pragma once

#include <vector>
#include "Character.h"
#include "ConsoleUI.h"

class TestingSandbox
{
public:
    TestingSandbox();

    // Program Flow
    void Run();

private:
    // Character Management
    void CreateCharacter();
    void ViewAllCharacters() const;
    void SelectCharacter();
    void CharacterMenu(Character& character);
    void ViewCharacterStats(const Character& character) const;

    // Member Variables
    ConsoleUI consoleUI_;
    std::vector<Character> characters_;
    bool isRunning_;
};