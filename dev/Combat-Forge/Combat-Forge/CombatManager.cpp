#include "CombatManager.h"
#include "CharacterTemplate.h"
#include "CombatSystem.h"
#include "CombatAI.h"
#include "CombatAction.h"
#include "Utilities.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Defines the functions declared in CombatManager.h.
// The CombatManager class is responsible for managing combat simulations within the application. 
// This includes selecting combat participants, starting combat, managing character turns and rounds, executing combat actions, and displaying combat outcomes.
// The class accesses stored characters through CharacterManager Classes and uses CharacterTemplate Classes to generate temporary opponents.
// The class uses CombatSystem Classes to calculate and apply damage and healing. It also uses CombatAI Classes to determine which combat actions automated opponents perform.
// The class uses ConsoleUI Classes to display menus and combat status, and Utilities to receive and validate user input.
// This class does not maintain its own collection of stored characters or perform its own damage and healing calculations.
// Its main purpose is to connect the systems needed for combat and manage the flow of combat simulations separately from application and character management.

//================================ CONSTRUCTOR =================================

CombatManager::CombatManager(ConsoleUI& consoleUI, CharacterManager& characterManager) :
    consoleUI_(consoleUI),
    characterManager_(characterManager)
{}

//==============================================================================
//============================= COMBAT MANAGEMENT ==============================
//==============================================================================

// Displays the available combat simulation options.
void CombatManager::CombatSimulationMenu()
{
    // Initialize Menu State
    bool isSelectingSimulation = true;

    while (isSelectingSimulation)
    {
        // Display Menu UI
        Utilities::ClearConsole();
        consoleUI_.DisplayCombatSimulationMenu();

        // Get User Selection
        int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 3);

        // Process Menu Selection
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

// Starts combat between two characters stored in CharacterManager.
void CombatManager::StartCharacterCombat(bool isSecondCharacterAI)
{
    // Retrieve Stored Characters
    const std::vector<Character>& characters = characterManager_.GetCharacters();

    Utilities::ClearConsole();

    // Validate Character Availability
    if (characters.size() < 2)
    {
        std::cout << "At least two characters are required.\n";
        Utilities::PauseConsole();
        return;
    }

    // Select First Character
    Character* firstCharacter = SelectCombatParticipant();

    if (firstCharacter == nullptr)
    {
        return;
    }

    // Select Second Character
    Character* secondCharacter = SelectCombatParticipant(firstCharacter);

    if (secondCharacter == nullptr)
    {
        return;
    }

    // Start Combat
    RunCombatSimulation(*firstCharacter, *secondCharacter, isSecondCharacterAI);
}

// Starts combat between a stored character and a randomly generated opponent.
void CombatManager::StartRandomCombat()
{
    // Retrieve Stored Characters
    const std::vector<Character>& characters = characterManager_.GetCharacters();

    Utilities::ClearConsole();

    // Validate Character Availability
    if (characters.empty())
    {
        std::cout << "At least one character is required.\n";
        Utilities::PauseConsole();
        return;
    }

    // Select Player Character
    Character* selectedCharacter = SelectCombatParticipant();

    if (selectedCharacter == nullptr)
    {
        return;
    }

    // Generate Temporary Opponent
    Character opponent = CharacterTemplate::GenerateRandomOpponent();

    // Start Combat
    RunCombatSimulation(*selectedCharacter, opponent, true);
}

// Allows the user to select a valid character to participate in combat.
Character* CombatManager::SelectCombatParticipant(const Character* excludedCharacter) const
{
    // Retrieve Stored Characters
    const std::vector<Character>& characters = characterManager_.GetCharacters();

    while (true)
    {
        // Display Character List
        Utilities::ClearConsole();
        characterManager_.ViewAllCharacters();
        std::cout << "\n";

        // Get User Selection
        int selection = Utilities::GetIntegerInRange("Select Combat Participant (0 to Cancel): ", 0, static_cast<int>(characters.size()));

        // Cancel Character Selection
        if (selection == 0)
        {
            return nullptr;
        }

        // Retrieve Selected Character
        Character* character = characterManager_.GetCharacter(selection - 1);

        // Validate Character Pointer
        if (character == nullptr)
        {
            std::cout << "Invalid character selection.\n";
            Utilities::PauseConsole();
            continue;
        }

        // Prevent Duplicate Participants
        if (character == excludedCharacter)
        {
            std::cout << "This character has already been selected.\n";
            Utilities::PauseConsole();
            continue;
        }

        // Prevent Defeated Participants
        if (character->IsDefeated())
        {
            std::cout << character->GetName() << " is defeated and cannot participate in combat.\n";
            Utilities::PauseConsole();
            continue;
        }

        return character;
    }
}

//==============================================================================
//============================== COMBAT SIMULATION =============================
//==============================================================================

// Controls combat rounds, character turns, actions, and combat completion.
void CombatManager::RunCombatSimulation(Character& firstCharacter, Character& secondCharacter, bool isSecondCharacterAI)
{
    // Initialize Combat State
    bool isCombatActive = true;
    bool isFirstCharacterTurn = true;

    int round = 1;

    // Initialize Combat Action History
    std::string firstCharacterAction = firstCharacter.GetName() + ": No action performed.";
    std::string secondCharacterAction = secondCharacter.GetName() + ": No action performed.";
    std::string lastCombatAction = "Combat simulation started.";

    while (isCombatActive && firstCharacter.IsAlive() && secondCharacter.IsAlive())
    {
        // Determine Current Combat Participants
        Character& currentCharacter = isFirstCharacterTurn ? firstCharacter : secondCharacter;
        Character& targetCharacter = isFirstCharacterTurn ? secondCharacter : firstCharacter;

        bool isAITurn = !isFirstCharacterTurn && isSecondCharacterAI;

        CombatAction action = CombatAction::PassTurn;

        // Automated Combat Action
        if (isAITurn)
        {
            action = CombatAI::SelectAction(currentCharacter);
        }
        else
        {
            // Display Combat UI
            Utilities::ClearConsole();
            consoleUI_.DisplayCombatStatus(firstCharacter, secondCharacter);
            consoleUI_.DisplayCombatTurn(round, currentCharacter);
            consoleUI_.DisplayCombatActions(firstCharacterAction, secondCharacterAction);
            consoleUI_.DisplayCombatActionMenu();

            // Get User Selection
            int selection = Utilities::GetIntegerInRange("Enter Selection: ", 0, 4);

            // Process Menu Selection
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

        // Execute Selected Combat Action
        switch (action)
        {
        case CombatAction::PhysicalAttack:
            lastCombatAction = PerformPhysicalAttack(currentCharacter, targetCharacter);
            break;
        case CombatAction::MagicalAttack:
            lastCombatAction = PerformMagicalAttack(currentCharacter, targetCharacter);
            break;
        case CombatAction::Heal:
            lastCombatAction = PerformHealing(currentCharacter);
            break;
        case CombatAction::PassTurn:
            lastCombatAction = currentCharacter.GetName() + " has passed their turn.";
            break;
        case CombatAction::EndCombat:
            isCombatActive = false;
            break;
        }

        // Update Combat Action History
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

        // Advance Combat Turn and Round
        if (isCombatActive && firstCharacter.IsAlive() && secondCharacter.IsAlive())
        {
            if (!isFirstCharacterTurn)
            {
                round++;
            }

            isFirstCharacterTurn = !isFirstCharacterTurn;
        }
    }

    // Display Final Combat Results
    Utilities::ClearConsole();
    consoleUI_.DisplayCombatStatus(firstCharacter, secondCharacter);
    consoleUI_.DisplayCombatActions(firstCharacterAction, secondCharacterAction);
    consoleUI_.DisplayCombatOutcome(firstCharacter, secondCharacter);

    Utilities::PauseConsole();
}

//==============================================================================
//=============================== COMBAT ACTIONS ===============================
//==============================================================================

// Calculates and applies physical damage to the target character.
std::string CombatManager::PerformPhysicalAttack(Character& attacker, Character& target)
{
    // Calculate and Apply Damage
    float damage = CombatSystem::CalculatePhysicalDamage(attacker);
    float appliedDamage = CombatSystem::ApplyDamage(target, damage);

    // Generate Combat Action Result
    std::ostringstream result;
    result << attacker.GetName() << " dealt " << appliedDamage << " physical damage to " << target.GetName() << ".";

    return result.str();
}

// Calculates and applies magical damage to the target character.
std::string CombatManager::PerformMagicalAttack(Character& attacker, Character& target)
{
    // Calculate and Apply Damage
    float damage = CombatSystem::CalculateMagicalDamage(attacker);
    float appliedDamage = CombatSystem::ApplyDamage(target, damage);

    // Generate Combat Action Result
    std::ostringstream result;
    result << attacker.GetName() << " dealt " << appliedDamage << " magical damage to " << target.GetName() << ".";

    return result.str();
}

// Calculates and restores health to the character performing the healing action.
std::string CombatManager::PerformHealing(Character& healer)
{
    // Calculate and Apply Healing
    float healing = CombatSystem::CalculateHealing(healer);
    float appliedHealing = CombatSystem::ApplyHealing(healer, healing);

    // Generate Combat Action Result
    std::ostringstream result;
    result << healer.GetName() << " restored " << appliedHealing << " health.";

    return result.str();
}