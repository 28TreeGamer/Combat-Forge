#include "TestingSandbox.h"
#include "Testing.h"
#include "Utilities.h"
#include "CharacterTemplate.h"
#include "CombatSystem.h"
#include "CombatAI.h"
#include "CombatAction.h"
#include <iostream>
#include <string>
#include <sstream>

// Constructor
TestingSandbox::TestingSandbox() :
    consoleUI_(),
    characters_(),
    isRunning_(true)
{}

// Main Application
void TestingSandbox::Run()
{
    while (isRunning_)
    {
        Utilities::ClearConsole();

        consoleUI_.DisplayMainMenu();

        int selection = Utilities::GetIntegerInRange(
            "Enter Selection: ", 0, 6);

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
            RemoveCharacter();
            break;

        case 5:
            CombatSimulationMenu();
            break;

        case 6:
            Utilities::ClearConsole();
            RunAllTests();
            Utilities::PauseConsole();
            break;

        case 0:
            isRunning_ = false;
            Utilities::ClearConsole();

            std::cout << "Exiting Combat Forge..."
                << std::endl;
            break;
        }
    }
}

// Character Management
void TestingSandbox::CreateCharacter()
{
    Utilities::ClearConsole();

    std::cout << "===== CREATE CHARACTER =====" << std::endl;
    std::cout << std::endl;

    std::string name = Utilities::GetStringInput(
        "Enter Character Name: ");

    Character character(name);

    SelectCharacterClass(character);

    characters_.push_back(character);

    Utilities::ClearConsole();

    std::cout << character.GetName()
        << " has been successfully created";

    if (character.GetCharacterClass() == CharacterClass::None)
    {
        std::cout << " with no assigned class.";
    }
    else
    {
        std::cout << " as a "
            << character.GetClassName()
            << " Class.";
    }

    std::cout << std::endl;

    Utilities::PauseConsole();
}

void TestingSandbox::SelectCharacterClass(Character& character)
{
    Utilities::ClearConsole();

    consoleUI_.DisplayCharacterClassMenu();

    std::cout << "Character: "
        << character.GetName() << std::endl;

    std::cout << std::endl;

    int selection = Utilities::GetIntegerInRange(
        "Enter Selection: ", 0, 4);

    switch (selection)
    {
    case 1:
        CharacterTemplate::ApplyTemplate(
            character, CharacterClass::Custom);

        EditCharacter(character);
        break;

    case 2:
        CharacterTemplate::ApplyTemplate(
            character, CharacterClass::Warrior);
        break;

    case 3:
        CharacterTemplate::ApplyTemplate(
            character, CharacterClass::Mage);
        break;

    case 4:
        CharacterTemplate::ApplyTemplate(
            character, CharacterClass::Ranger);
        break;

    case 0:
        CharacterTemplate::ApplyTemplate(
            character, CharacterClass::None);
        break;
    }
}

void TestingSandbox::ViewAllCharacters() const
{
    std::cout << "===== ALL CHARACTERS =====" << std::endl;
    std::cout << std::endl;

    if (characters_.empty())
    {
        std::cout << "No characters have been created."
            << std::endl;
        return;
    }

    for (std::size_t i = 0; i < characters_.size(); i++)
    {
        const Character& character = characters_[i];

        std::cout << i + 1 << ". "
            << character.GetName() << " - ";

        if (character.GetCharacterClass() == CharacterClass::None)
        {
            std::cout << "No Class";
        }
        else
        {
            std::cout << character.GetClassName()
                << " Class";
        }

        std::cout << std::endl;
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
        std::cout << "No characters are available."
            << std::endl;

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

void TestingSandbox::RemoveCharacter()
{
    Utilities::ClearConsole();

    if (characters_.empty())
    {
        std::cout << "No characters are available to remove."
            << std::endl;

        Utilities::PauseConsole();
        return;
    }

    ViewAllCharacters();

    std::cout << std::endl;

    int selection = Utilities::GetIntegerInRange(
        "Select Character to Remove (0 to Return): ",
        0,
        static_cast<int>(characters_.size()));

    if (selection == 0)
    {
        return;
    }

    std::string name = characters_[selection - 1].GetName();

    bool confirmed = Utilities::GetConfirmation(
        "Are you sure you want to remove " + name + "?");

    if (confirmed)
    {
        characters_.erase(
            characters_.begin() + (selection - 1));

        std::cout << name
            << " has been successfully removed."
            << std::endl;
    }
    else
    {
        std::cout << "Character removal cancelled."
            << std::endl;
    }

    Utilities::PauseConsole();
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

        std::cout << "Class: "
            << character.GetClassName() << std::endl;

        std::cout << std::endl;

        int selection = Utilities::GetIntegerInRange(
            "Enter Selection: ", 0, 3);

        switch (selection)
        {
        case 1:
            Utilities::ClearConsole();
            ViewCharacterStats(character);
            Utilities::PauseConsole();
            break;

        case 2:
            EditCharacter(character);
            break;

        case 3:
            ManageResources(character);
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

    std::cout << "===== CHARACTER STATS =====" << std::endl;
    std::cout << std::endl;

    std::cout << "Name: "
        << character.GetName() << std::endl;

    std::cout << "Class: "
        << character.GetClassName() << std::endl;

    std::cout << std::endl;

    // Resources
    std::cout << "===== RESOURCES =====" << std::endl;

    std::cout << "Health: "
        << stats.GetHealth().GetCurrentValue()
        << " / "
        << stats.GetHealth().GetMaxValue()
        << std::endl;

    std::cout << "Stamina: "
        << stats.GetStamina().GetCurrentValue()
        << " / "
        << stats.GetStamina().GetMaxValue()
        << std::endl;

    std::cout << "Mana: "
        << stats.GetMana().GetCurrentValue()
        << " / "
        << stats.GetMana().GetMaxValue()
        << std::endl;

    std::cout << std::endl;

    // Attributes
    std::cout << "===== ATTRIBUTES =====" << std::endl;

    std::cout << "Strength: "
        << stats.GetStrength() << std::endl;

    std::cout << "Dexterity: "
        << stats.GetDexterity() << std::endl;

    std::cout << "Intelligence: "
        << stats.GetIntelligence() << std::endl;

    std::cout << "Vitality: "
        << stats.GetVitality() << std::endl;

    std::cout << "Endurance: "
        << stats.GetEndurance() << std::endl;

    std::cout << "Wisdom: "
        << stats.GetWisdom() << std::endl;
}

// Character Editing
void TestingSandbox::EditCharacter(Character& character)
{
    bool isEditingCharacter = true;

    while (isEditingCharacter && isRunning_)
    {
        Utilities::ClearConsole();

        consoleUI_.DisplayCharacterEditMenu();

        std::cout << "Selected Character: "
            << character.GetName() << std::endl;

        std::cout << std::endl;

        int selection = Utilities::GetIntegerInRange(
            "Enter Selection: ", 0, 3);

        switch (selection)
        {
        case 1:
            EditCharacterName(character);
            break;

        case 2:
            EditResourceStats(character);
            break;

        case 3:
            EditCharacterAttributes(character);
            break;

        case 0:
            isEditingCharacter = false;
            break;
        }
    }
}

void TestingSandbox::EditCharacterName(Character& character)
{
    Utilities::ClearConsole();

    std::cout << "===== EDIT CHARACTER NAME ====="
        << std::endl;

    std::cout << std::endl;

    std::cout << "Current Name: "
        << character.GetName() << std::endl;

    std::string newName = Utilities::GetStringInput(
        "Enter New Name: ");

    character.SetName(newName);

    std::cout << std::endl;

    std::cout << "Character name successfully updated to "
        << character.GetName() << "." << std::endl;

    Utilities::PauseConsole();
}

// Resource Stat Editing
void TestingSandbox::EditResourceStats(Character& character)
{
    bool isEditingResources = true;

    CharacterStats& stats = character.GetStats();

    while (isEditingResources && isRunning_)
    {
        Utilities::ClearConsole();

        consoleUI_.DisplayResourceStatsEditMenu();

        std::cout << "Selected Character: "
            << character.GetName() << std::endl;

        std::cout << std::endl;

        int selection = Utilities::GetIntegerInRange(
            "Enter Selection: ", 0, 3);

        switch (selection)
        {
        case 1:
            EditResourceStat(stats.GetHealth(), "Health");
            break;

        case 2:
            EditResourceStat(stats.GetStamina(), "Stamina");
            break;

        case 3:
            EditResourceStat(stats.GetMana(), "Mana");
            break;

        case 0:
            isEditingResources = false;
            break;
        }
    }
}

void TestingSandbox::EditResourceStat(
    Resource& resource,
    const std::string& resourceName)
{
    bool isEditingResource = true;

    while (isEditingResource && isRunning_)
    {
        Utilities::ClearConsole();

        std::cout << "===== EDIT "
            << resourceName << " =====" << std::endl;

        std::cout << std::endl;

        std::cout << "Current Value: "
            << resource.GetCurrentValue() << std::endl;

        std::cout << "Maximum Value: "
            << resource.GetMaxValue() << std::endl;

        std::cout << "Regeneration Rate: "
            << resource.GetRegenRate() << std::endl;

        std::cout << std::endl;

        std::cout << "1. Edit Maximum Value" << std::endl;
        std::cout << "2. Edit Regeneration Rate" << std::endl;
        std::cout << "0. Return to Resource Stats" << std::endl;

        std::cout << std::endl;

        int selection = Utilities::GetIntegerInRange(
            "Enter Selection: ", 0, 2);

        switch (selection)
        {
        case 1:
        {
            float newValue = Utilities::GetFloatInRange(
                "Enter New Maximum Value: ",
                0.0f, 999999.0f);

            resource.SetMaxValue(newValue);

            std::cout << resourceName
                << " maximum value successfully updated."
                << std::endl;

            Utilities::PauseConsole();
            break;
        }

        case 2:
        {
            float newValue = Utilities::GetFloatInRange(
                "Enter New Regeneration Rate: ",
                0.0f, 999999.0f);

            resource.SetRegenRate(newValue);

            std::cout << resourceName
                << " regeneration rate successfully updated."
                << std::endl;

            Utilities::PauseConsole();
            break;
        }

        case 0:
            isEditingResource = false;
            break;
        }
    }
}

// Attribute Editing
void TestingSandbox::EditCharacterAttributes(
    Character& character)
{
    bool isEditingAttributes = true;

    while (isEditingAttributes && isRunning_)
    {
        Utilities::ClearConsole();

        consoleUI_.DisplayAttributeEditMenu();

        std::cout << "Selected Character: "
            << character.GetName() << std::endl;

        std::cout << std::endl;

        int selection = Utilities::GetIntegerInRange(
            "Enter Selection: ", 0, 6);

        if (selection == 0)
        {
            isEditingAttributes = false;
        }
        else
        {
            EditCharacterAttribute(character, selection);
        }
    }
}

void TestingSandbox::EditCharacterAttribute(
    Character& character, int selection)
{
    Utilities::ClearConsole();

    CharacterStats& stats = character.GetStats();

    std::string attributeName;
    float currentValue = 0.0f;

    // Retrieve Selected Attribute
    switch (selection)
    {
    case 1:
        attributeName = "Strength";
        currentValue = stats.GetStrength();
        break;

    case 2:
        attributeName = "Dexterity";
        currentValue = stats.GetDexterity();
        break;

    case 3:
        attributeName = "Intelligence";
        currentValue = stats.GetIntelligence();
        break;

    case 4:
        attributeName = "Vitality";
        currentValue = stats.GetVitality();
        break;

    case 5:
        attributeName = "Endurance";
        currentValue = stats.GetEndurance();
        break;

    case 6:
        attributeName = "Wisdom";
        currentValue = stats.GetWisdom();
        break;

    default:
        return;
    }

    // Display Selected Attribute
    std::cout << "===== EDIT ATTRIBUTE =====" << std::endl;
    std::cout << std::endl;

    std::cout << "Character: "
        << character.GetName() << std::endl;

    std::cout << "Attribute: "
        << attributeName << std::endl;

    std::cout << "Current Value: "
        << currentValue << std::endl;

    std::cout << std::endl;

    float newValue = Utilities::GetFloatInRange(
        "Enter New Value: ", 0.0f, 999999.0f);

    // Update Selected Attribute
    switch (selection)
    {
    case 1:
        stats.SetStrength(newValue);
        break;

    case 2:
        stats.SetDexterity(newValue);
        break;

    case 3:
        stats.SetIntelligence(newValue);
        break;

    case 4:
        stats.SetVitality(newValue);
        break;

    case 5:
        stats.SetEndurance(newValue);
        break;

    case 6:
        stats.SetWisdom(newValue);
        break;
    }

    std::cout << std::endl;

    std::cout << attributeName
        << " successfully updated from "
        << currentValue << " to "
        << newValue << "." << std::endl;

    Utilities::PauseConsole();
}

// Resource Management
void TestingSandbox::ManageResources(Character& character)
{
    bool isManagingResources = true;

    CharacterStats& stats = character.GetStats();

    while (isManagingResources && isRunning_)
    {
        Utilities::ClearConsole();

        consoleUI_.DisplayResourceManagementMenu();

        std::cout << "Selected Character: "
            << character.GetName() << std::endl;

        std::cout << std::endl;

        int selection = Utilities::GetIntegerInRange(
            "Enter Selection: ", 0, 5);

        switch (selection)
        {
        case 1:
            ModifyResource(stats.GetHealth(), "Health");
            break;

        case 2:
            ModifyResource(stats.GetStamina(), "Stamina");
            break;

        case 3:
            ModifyResource(stats.GetMana(), "Mana");
            break;

        case 4:
            stats.RegenerateResources();

            std::cout << "All resources have been regenerated."
                << std::endl;

            Utilities::PauseConsole();
            break;

        case 5:
            stats.RestoreAllResources();

            std::cout << "All resources have been fully restored."
                << std::endl;

            Utilities::PauseConsole();
            break;

        case 0:
            isManagingResources = false;
            break;
        }
    }
}

void TestingSandbox::ModifyResource(
    Resource& resource,
    const std::string& resourceName)
{
    bool isModifyingResource = true;

    while (isModifyingResource && isRunning_)
    {
        Utilities::ClearConsole();

        std::cout << "===== MODIFY "
            << resourceName << " =====" << std::endl;

        std::cout << std::endl;

        std::cout << "Current Value: "
            << resource.GetCurrentValue() << std::endl;

        std::cout << "Maximum Value: "
            << resource.GetMaxValue() << std::endl;

        std::cout << "Regeneration Rate: "
            << resource.GetRegenRate() << std::endl;

        std::cout << std::endl;

        std::cout << "1. Add " << resourceName << std::endl;
        std::cout << "2. Remove " << resourceName << std::endl;
        std::cout << "3. Consume " << resourceName << std::endl;
        std::cout << "4. Regenerate " << resourceName << std::endl;
        std::cout << "5. Fully Restore " << resourceName << std::endl;
        std::cout << "0. Return to Modify Resources" << std::endl;

        std::cout << std::endl;

        int selection = Utilities::GetIntegerInRange(
            "Enter Selection: ", 0, 5);

        float previousValue = resource.GetCurrentValue();

        switch (selection)
        {
        case 1:
        {
            float amount = Utilities::GetFloatInRange(
                "Enter Amount to Add: ",
                0.0f, 999999.0f);

            resource.RestoreResource(amount);
            break;
        }

        case 2:
        {
            float amount = Utilities::GetFloatInRange(
                "Enter Amount to Remove: ",
                0.0f, 999999.0f);

            resource.ModifyResource(-amount);
            break;
        }

        case 3:
        {
            float amount = Utilities::GetFloatInRange(
                "Enter Amount to Consume: ",
                0.0f, 999999.0f);

            if (resource.ConsumeResource(amount))
            {
                std::cout << resourceName
                    << " successfully consumed."
                    << std::endl;
            }
            else
            {
                std::cout << "Insufficient "
                    << resourceName << "." << std::endl;
            }

            break;
        }

        case 4:
            resource.RegenerateResource();
            break;

        case 5:
            resource.SetCurrentValue(resource.GetMaxValue());
            break;

        case 0:
            isModifyingResource = false;
            break;
        }

        if (selection != 0)
        {
            std::cout << std::endl;

            std::cout << resourceName
                << " changed from "
                << previousValue << " to "
                << resource.GetCurrentValue()
                << "." << std::endl;

            Utilities::PauseConsole();
        }
    }
}

// Combat Simulation
void TestingSandbox::CombatSimulationMenu()
{
    bool isSelectingSimulation = true;

    while (isSelectingSimulation && isRunning_)
    {
        Utilities::ClearConsole();

        consoleUI_.DisplayCombatSimulationMenu();

        int selection = Utilities::GetIntegerInRange(
            "Enter Selection: ", 0, 3);

        switch (selection)
        {
        case 1:
            StartCharacterCombat(false);
            break;

        case 2:
            StartCharacterCombat(true);
            break;

        case 3:
            StartRandomCombat();
            break;

        case 0:
            isSelectingSimulation = false;
            break;
        }
    }
}

void TestingSandbox::StartCharacterCombat(
    bool isSecondCharacterAI)
{
    Utilities::ClearConsole();

    // Validate Character Availability
    if (characters_.size() < 2)
    {
        std::cout << "At least two characters are required."
            << std::endl;

        Utilities::PauseConsole();
        return;
    }

    // Select First Character
    int firstIndex = SelectCombatParticipant();

    if (firstIndex == -1)
    {
        return;
    }

    // Select Second Character
    int secondIndex = SelectCombatParticipant(firstIndex);

    if (secondIndex == -1)
    {
        return;
    }

    // Combat Participants
    Character& firstCharacter = characters_[firstIndex];
    Character& secondCharacter = characters_[secondIndex];

    // Start Combat
    RunCombatSimulation(
        firstCharacter,
        secondCharacter,
        isSecondCharacterAI);
}

void TestingSandbox::StartRandomCombat()
{
    Utilities::ClearConsole();

    // Validate Character Availability
    if (characters_.empty())
    {
        std::cout << "At least one character is required."
            << std::endl;

        Utilities::PauseConsole();
        return;
    }

    // Select Player Character
    int selection = SelectCombatParticipant();

    if (selection == -1)
    {
        return;
    }

    Character& selectedCharacter = characters_[selection];

    // Generate Temporary Opponent
    Character opponent =
        CharacterTemplate::GenerateRandomOpponent();

    // Start Combat
    RunCombatSimulation(
        selectedCharacter,
        opponent,
        true);
}

int TestingSandbox::SelectCombatParticipant(
    int excludedIndex) const
{
    while (true)
    {
        Utilities::ClearConsole();

        ViewAllCharacters();

        std::cout << std::endl;

        int selection = Utilities::GetIntegerInRange(
            "Select Combat Participant (0 to Cancel): ",
            0,
            static_cast<int>(characters_.size()));

        if (selection == 0)
        {
            return -1;
        }

        int index = selection - 1;

        // Prevent Duplicate Participants
        if (index == excludedIndex)
        {
            std::cout << "This character has already been selected."
                << std::endl;

            Utilities::PauseConsole();
            continue;
        }

        // Prevent Defeated Participants
        if (characters_[index].IsDefeated())
        {
            std::cout << characters_[index].GetName()
                << " is defeated and cannot participate in combat."
                << std::endl;

            Utilities::PauseConsole();
            continue;
        }

        return index;
    }
}

void TestingSandbox::RunCombatSimulation(
    Character& firstCharacter,
    Character& secondCharacter,
    bool isSecondCharacterAI)
{
    bool isCombatActive = true;
    bool isFirstCharacterTurn = true;

    int round = 1;

    std::string firstCharacterAction =
        firstCharacter.GetName() + ": No action performed.";

    std::string secondCharacterAction =
        secondCharacter.GetName() + ": No action performed.";

    std::string lastCombatAction =
        "Combat simulation started.";

    while (isCombatActive && isRunning_
        && firstCharacter.IsAlive()
        && secondCharacter.IsAlive())
    {
        // Current Combat Participants
        Character& currentCharacter = isFirstCharacterTurn
            ? firstCharacter : secondCharacter;

        Character& targetCharacter = isFirstCharacterTurn
            ? secondCharacter : firstCharacter;

        bool isAITurn =
            !isFirstCharacterTurn && isSecondCharacterAI;

        CombatAction action = CombatAction::PassTurn;

        // Automated Combat Action
        if (isAITurn)
        {
            action = CombatAI::SelectAction(currentCharacter);
        }
        else
        {
            // Display Combat Status
            Utilities::ClearConsole();

            consoleUI_.DisplayCombatStatus(
                firstCharacter, secondCharacter);

            // Combat Information
            std::cout << "Round: "
                << round << std::endl;

            std::cout << "Current Turn: "
                << currentCharacter.GetName() << std::endl;

            std::cout << std::string(70, '-') << std::endl;

            // Recent Combat Actions
            std::cout << "RECENT COMBAT ACTIONS" << std::endl;
            std::cout << std::endl;

            std::cout << firstCharacterAction << std::endl;
            std::cout << secondCharacterAction << std::endl;

            std::cout << std::string(70, '=') << std::endl;

            // Player Combat Action
            consoleUI_.DisplayCombatActionMenu();

            int selection = Utilities::GetIntegerInRange(
                "Enter Selection: ", 0, 4);

            switch (selection)
            {
            case 1:
                action = CombatAction::PhysicalAttack;
                break;

            case 2:
                action = CombatAction::MagicalAttack;
                break;

            case 3:
                action = CombatAction::Heal;
                break;

            case 4:
                action = CombatAction::PassTurn;
                break;

            case 0:
                action = CombatAction::EndCombat;
                break;
            }
        }

        // Execute Combat Action
        switch (action)
        {
        case CombatAction::PhysicalAttack:
            lastCombatAction = PerformPhysicalAttack(
                currentCharacter, targetCharacter);
            break;

        case CombatAction::MagicalAttack:
            lastCombatAction = PerformMagicalAttack(
                currentCharacter, targetCharacter);
            break;

        case CombatAction::Heal:
            lastCombatAction = PerformHealing(currentCharacter);
            break;

        case CombatAction::PassTurn:
            lastCombatAction = currentCharacter.GetName()
                + " has passed their turn.";
            break;

        case CombatAction::EndCombat:
            isCombatActive = false;
            break;
        }

        // Update Recent Combat Actions
        if (isCombatActive)
        {
            if (isFirstCharacterTurn)
            {
                firstCharacterAction = lastCombatAction;
            }
            else
            {
                secondCharacterAction = lastCombatAction;
            }
        }

        // Advance Combat Turn
        if (isCombatActive
            && firstCharacter.IsAlive()
            && secondCharacter.IsAlive())
        {
            if (!isFirstCharacterTurn)
            {
                round++;
            }

            isFirstCharacterTurn = !isFirstCharacterTurn;
        }
    }

    // Combine Final Combat Actions
    std::ostringstream finalCombatActions;

    finalCombatActions << firstCharacterAction
        << std::endl
        << secondCharacterAction;

    // Display Combat Outcome
    DisplayCombatOutcome(
        firstCharacter,
        secondCharacter,
        finalCombatActions.str());
}

// Combat Actions
std::string TestingSandbox::PerformPhysicalAttack(
    Character& attacker, Character& target)
{
    float damage = CombatSystem::CalculatePhysicalDamage(
        attacker);

    float appliedDamage = CombatSystem::ApplyDamage(
        target, damage);

    std::ostringstream result;

    result << attacker.GetName()
        << " dealt " << appliedDamage
        << " physical damage to "
        << target.GetName() << ".";

    return result.str();
}

std::string TestingSandbox::PerformMagicalAttack(
    Character& attacker, Character& target)
{
    float damage = CombatSystem::CalculateMagicalDamage(
        attacker);

    float appliedDamage = CombatSystem::ApplyDamage(
        target, damage);

    std::ostringstream result;

    result << attacker.GetName()
        << " dealt " << appliedDamage
        << " magical damage to "
        << target.GetName() << ".";

    return result.str();
}

std::string TestingSandbox::PerformHealing(Character& healer)
{
    float healing = CombatSystem::CalculateHealing(healer);

    float appliedHealing = CombatSystem::ApplyHealing(
        healer, healing);

    std::ostringstream result;

    result << healer.GetName()
        << " restored " << appliedHealing
        << " health.";

    return result.str();
}

// Combat Outcome
void TestingSandbox::DisplayCombatOutcome(
    const Character& firstCharacter,
    const Character& secondCharacter,
    const std::string& lastCombatAction) const
{
    Utilities::ClearConsole();

    consoleUI_.DisplayCombatStatus(
        firstCharacter, secondCharacter);

    // Recent Combat Actions
    std::cout << "RECENT COMBAT ACTIONS" << std::endl;
    std::cout << std::endl;

    std::cout << lastCombatAction << std::endl;

    std::cout << std::string(70, '=') << std::endl;

    // Combat Outcome
    std::cout << "COMBAT OUTCOME" << std::endl;
    std::cout << std::string(70, '-') << std::endl;

    if (firstCharacter.IsDefeated())
    {
        std::cout << "Winner: "
            << secondCharacter.GetName() << std::endl;

        std::cout << "Defeated: "
            << firstCharacter.GetName() << std::endl;
    }
    else if (secondCharacter.IsDefeated())
    {
        std::cout << "Winner: "
            << firstCharacter.GetName() << std::endl;

        std::cout << "Defeated: "
            << secondCharacter.GetName() << std::endl;
    }
    else
    {
        std::cout << "Combat simulation ended manually."
            << std::endl;

        std::cout << "No winner was determined."
            << std::endl;
    }

    std::cout << std::string(70, '=') << std::endl;

    Utilities::PauseConsole();
}