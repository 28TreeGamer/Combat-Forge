#include "CombatManager.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "CharacterTemplate.h"
#include "EnumLibrary.h"
#include "CombatAI.h"
#include "CombatSystem.h"
#include "ConsoleColor.h"
#include "Utilities.h"
#include "ConsoleUI.h"
#include "CharacterManager.h"
#include "Character.h"

// Manages combat simulations between characters.
// Controls participant selection, turn order, combat actions, and character progression.
// Works with CharacterManager, CombatSystem, CombatAI, and ConsoleUI to run combat.

//============================================================================================================================================================
//================================ CONSTRUCTOR ===============================================================================================================
//============================================================================================================================================================

CombatManager::CombatManager(ConsoleUI& consoleUI, CharacterManager& characterManager) :
    consoleUI_(consoleUI),
    characterManager_(characterManager)
{}

//============================================================================================================================================================
//============================= COMBAT MANAGEMENT ============================================================================================================
//============================================================================================================================================================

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
        ConsoleColor::Print("At least two characters are required.\n", ConsoleColor::Color::Yellow);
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
        ConsoleColor::Print("At least one character is required.\n", ConsoleColor::Color::Yellow);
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
    Character opponent = CharacterTemplate::GenerateRandomOpponent(selectedCharacter->GetLevel());

    // Start Combat
    RunCombatSimulation(*selectedCharacter, opponent, true, true);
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
            ConsoleColor::Print("Invalid character selection.\n", ConsoleColor::Color::Red);
            Utilities::PauseConsole();
            continue;
        }

        // Prevent Duplicate Participants
        if (character == excludedCharacter)
        {
            ConsoleColor::Print("This character has already been selected.\n", ConsoleColor::Color::Yellow);
            Utilities::PauseConsole();
            continue;
        }

        // Prevent Defeated Participants
        if (character->IsDefeated())
        {
            ConsoleColor::Print(character->GetName() + " is defeated and cannot participate in combat.\n", ConsoleColor::Color::Yellow);
            Utilities::PauseConsole();
            continue;
        }

        return character;
    }
}

//============================================================================================================================================================
//============================== COMBAT SIMULATION ===========================================================================================================
//============================================================================================================================================================

// Controls combat rounds, character turns, resource consumption, and combat completion.
void CombatManager::RunCombatSimulation(Character& firstCharacter, Character& secondCharacter, bool isSecondCharacterAI, bool isRandomOpponent)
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
            consoleUI_.DisplayCombatActionMenu(currentCharacter);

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
                if (!Utilities::GetConfirmation("Are you sure you want to end combat?"))
                {
                    continue;
                }
                action = CombatAction::EndCombat;
                break;
            }
        }

        // Validate and Consume Combat Resources
        bool canPerformAction = true;
        std::string failureMessage;

        switch (action)
        {
        case CombatAction::PhysicalAttack:
            canPerformAction = CombatSystem::ConsumePhysicalAttackCost(currentCharacter);
            failureMessage = "Insufficient stamina to perform a physical attack.";
            break;
        case CombatAction::MagicalAttack:
            canPerformAction = CombatSystem::ConsumeMagicalAttackCost(currentCharacter);
            failureMessage = "Insufficient mana to perform a magical attack.";
            break;
        case CombatAction::Heal:
            canPerformAction = CombatSystem::ConsumeHealingCost(currentCharacter);
            failureMessage = "Insufficient mana to perform a healing action.";
            break;
        case CombatAction::PassTurn:
        case CombatAction::EndCombat:
            break;
        }

        // Handle Unsuccessful Combat Actions
        if (!canPerformAction)
        {
            if (isAITurn)
            {
                action = CombatAction::PassTurn;
            }
            else
            {
                ConsoleColor::Print("\n" + failureMessage + "\n", ConsoleColor::Color::Yellow);
                Utilities::PauseConsole();
                continue;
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
                firstCharacter.GetStats().RegenerateResources();
                secondCharacter.GetStats().RegenerateResources();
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

    // Process Combat Progression
    if (isCombatActive)
    {
        ProcessCombatOutcome(firstCharacter, secondCharacter, isSecondCharacterAI, isRandomOpponent);
    }

    Utilities::PauseConsole();
}

// Processes character progression and recovery after completed combat.
void CombatManager::ProcessCombatOutcome(Character& firstCharacter, Character& secondCharacter, bool isSecondCharacterAI, bool isRandomOpponent)
{
    // Validate Combat Outcome
    bool isFirstCharacterDefeated = firstCharacter.IsDefeated();
    bool isSecondCharacterDefeated = secondCharacter.IsDefeated();

    if (isFirstCharacterDefeated == isSecondCharacterDefeated)
    {
        return;
    }

    // Store Previous Character States
    const Character previousFirstCharacter = firstCharacter;
    const Character previousSecondCharacter = secondCharacter;

    // Display Player Death
    if (isFirstCharacterDefeated)
    {
        consoleUI_.DisplayPlayerDeath(firstCharacter);
    }
    else if (!isSecondCharacterAI)
    {
        consoleUI_.DisplayPlayerDeath(secondCharacter);
    }

    // Process First Character Progression
    if (isFirstCharacterDefeated)
    {
        firstCharacter.RecordLoss();
    }
    else
    {
        firstCharacter.RecordWin();
    }

    // Process Second Character Progression
    if (!isRandomOpponent)
    {
        if (isSecondCharacterDefeated)
        {
            secondCharacter.RecordLoss();
        }
        else
        {
            secondCharacter.RecordWin();
        }
    }

    // Display Character Progression
    consoleUI_.DisplayCharacterProgression(previousFirstCharacter, firstCharacter);

    if (!isRandomOpponent)
    {
        consoleUI_.DisplayCharacterProgression(previousSecondCharacter, secondCharacter);
    }

    // Save Character Progression
    characterManager_.SaveCharacters();
}

//============================================================================================================================================================
//=============================== COMBAT ACTIONS =============================================================================================================
//============================================================================================================================================================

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