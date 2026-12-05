#include "TestingSandbox.h"
#include "Testing.h"
#include "Utilities.h"
#include <iostream>
#include <string>

// Default Constructor
TestingSandbox::TestingSandbox() :
    consoleUI_(),
    characters_(),
    isRunning_(true)
{}

// Program Flow
void TestingSandbox::Run()
{
    while (isRunning_)
    {
        Utilities::ClearConsole();

        consoleUI_.DisplayMainMenu();

        int selection = Utilities::GetIntegerInRange(
            "Enter Selection: ", 0, 4);

        switch (selection)
        {
        case 1:
            CreateCharacter();
            break;

        case 2:
            Utilities::ClearConsole();
            ViewAllCharacters();
            Utilities::PauseConsole();
            break;

        case 3:
            SelectCharacter();
            break;

        case 4:
            Utilities::ClearConsole();
            RunAllTests();
            Utilities::PauseConsole();
            break;

        case 0:
            isRunning_ = false;
            Utilities::ClearConsole();
            std::cout << "Exiting Combat Forge." << std::endl;
            break;
        }
    }
}

// Character Management
void TestingSandbox::CreateCharacter()
{
    Utilities::ClearConsole();

    std::cout << "======== CREATE CHARACTER ========" << std::endl;
    std::cout << std::endl;

    std::string name = Utilities::GetStringInput(
        "Enter Character Name: ");

    Character character(name);

    characters_.push_back(character);

    std::cout << std::endl;
    std::cout << name << " has been created." << std::endl;

    Utilities::PauseConsole();
}

void TestingSandbox::ViewAllCharacters() const
{
    if (characters_.empty())
    {
        std::cout << "No characters have been created." << std::endl;
        return;
    }

    std::cout << "========== CHARACTERS ==========" << std::endl;
    std::cout << std::endl;

    for (std::size_t i = 0; i < characters_.size(); i++)
    {
        std::cout << i + 1 << ". "
            << characters_[i].GetName() << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Total Characters: "
        << characters_.size() << std::endl;
}

void TestingSandbox::SelectCharacter()
{
    Utilities::ClearConsole();

    if (characters_.empty())
    {
        std::cout << "No characters have been created." << std::endl;

        Utilities::PauseConsole();
        return;
    }

    ViewAllCharacters();

    std::cout << std::endl;

    int selection = Utilities::GetIntegerInRange(
        "Select Character (0 to Return): ",
        0,
        static_cast<int>(characters_.size()));

    if (selection == 0)
    {
        return;
    }

    Character& character = characters_[selection - 1];

    CharacterMenu(character);
}

void TestingSandbox::CharacterMenu(Character& character)
{
    bool isManagingCharacter = true;

    while (isManagingCharacter && isRunning_)
    {
        Utilities::ClearConsole();

        consoleUI_.DisplayCharacterMenu();

        std::cout << "Selected Character: "
            << character.GetName() << std::endl;

        std::cout << std::endl;

        int selection = Utilities::GetIntegerInRange(
            "Enter Selection: ", 0, 1);

        switch (selection)
        {
        case 1:
            Utilities::ClearConsole();
            ViewCharacterStats(character);
            Utilities::PauseConsole();
            break;

        case 0:
            isManagingCharacter = false;
            break;
        }
    }
}

void TestingSandbox::ViewCharacterStats(
    const Character& character) const
{
    const CharacterStats& stats = character.GetStats();

    std::cout << "========== CHARACTER ==========" << std::endl;
    std::cout << "Name: " << character.GetName() << std::endl;
    std::cout << std::endl;

    std::cout << "Resources" << std::endl;

    std::cout << "Health: "
        << stats.GetHealth().GetCurrentValue() << " / "
        << stats.GetHealth().GetMaxValue() << std::endl;

    std::cout << "Stamina: "
        << stats.GetStamina().GetCurrentValue() << " / "
        << stats.GetStamina().GetMaxValue() << std::endl;

    std::cout << "Mana: "
        << stats.GetMana().GetCurrentValue() << " / "
        << stats.GetMana().GetMaxValue() << std::endl;

    std::cout << std::endl;
    std::cout << "Primary Attributes" << std::endl;

    std::cout << "Strength: " << stats.GetStrength() << std::endl;
    std::cout << "Dexterity: " << stats.GetDexterity() << std::endl;
    std::cout << "Intelligence: " << stats.GetIntelligence() << std::endl;
    std::cout << "Vitality: " << stats.GetVitality() << std::endl;
    std::cout << "Endurance: " << stats.GetEndurance() << std::endl;
    std::cout << "Wisdom: " << stats.GetWisdom() << std::endl;

    std::cout << std::endl;
    std::cout << "================================" << std::endl;
}