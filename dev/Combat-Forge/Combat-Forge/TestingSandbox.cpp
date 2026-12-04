#include "TestingSandbox.h"
#include "Testing.h"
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
        consoleUI_.DisplayMainMenu();

        int selection = 0;

        std::cout << "Enter Selection: ";

        if (!(std::cin >> selection))
        {
            std::cout << "Invalid input. Exiting program." << std::endl;
            return;
        }

        std::cout << std::endl;

        switch (selection)
        {
        case 1:
            CreateCharacter();
            break;

        case 2:
            ViewAllCharacters();
            break;

        case 3:
            SelectCharacter();
            break;

        case 4:
            RunAllTests();
            break;

        case 0:
            isRunning_ = false;
            std::cout << "Exiting Combat Forge." << std::endl;
            break;

        default:
            std::cout << "Invalid Selection." << std::endl;
            break;
        }

        std::cout << std::endl;
    }
}

// Character Management
void TestingSandbox::CreateCharacter()
{
    std::string name;

    std::cout << "Enter Character Name: ";
    std::getline(std::cin >> std::ws, name);

    Character character(name);

    characters_.push_back(character);

    std::cout << std::endl;
    std::cout << name << " has been created." << std::endl;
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
    std::cout << "Total Characters: " << characters_.size() << std::endl;
}

void TestingSandbox::SelectCharacter()
{
    if (characters_.empty())
    {
        std::cout << "No characters have been created." << std::endl;
        return;
    }

    ViewAllCharacters();

    int selection = 0;

    std::cout << std::endl;
    std::cout << "Select Character (0 to Return): ";

    if (!(std::cin >> selection))
    {
        std::cout << "Invalid input." << std::endl;
        isRunning_ = false;
        return;
    }

    if (selection == 0)
    {
        return;
    }

    if (selection < 1 ||
        static_cast<std::size_t>(selection) > characters_.size())
    {
        std::cout << "Invalid Character Selection." << std::endl;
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
        consoleUI_.DisplayCharacterMenu();

        std::cout << "Selected Character: "
            << character.GetName() << std::endl;

        std::cout << std::endl;

        int selection = 0;

        std::cout << "Enter Selection: ";

        if (!(std::cin >> selection))
        {
            std::cout << "Invalid input." << std::endl;
            isRunning_ = false;
            return;
        }

        std::cout << std::endl;

        switch (selection)
        {
        case 1:
            ViewCharacterStats(character);
            break;

        case 0:
            isManagingCharacter = false;
            break;

        default:
            std::cout << "Invalid Selection." << std::endl;
            break;
        }

        std::cout << std::endl;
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