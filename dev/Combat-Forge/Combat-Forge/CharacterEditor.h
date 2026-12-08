#pragma once

#include <string>
#include "Character.h"
#include "Resource.h"
#include "ConsoleUI.h"

// Declares the CharacterEditor class, its functions, and fields.
// The CharacterEditor class is responsible for making changes to characters.
// This includes changing character names, attributes, maximum resource values, current resource values, and resource regeneration rates.
// The class receives characters by reference from CharacterManager Class, allowing changes to be made directly to the original characters without creating separate copies.
// The class uses ConsoleUI Class to display menus and character information and Utilities Class to receive and validate user input.
// This class does not create, store, or remove characters.
// Its main purpose is to keep character editing separate from character storage, management, and visual presentation.

class CharacterEditor
{
public:
    // Constructor
    CharacterEditor(ConsoleUI& consoleUI);

    // Character Editing
    void EditCharacter(Character& character);

    // Resource Management
    void ManageResources(Character& character);

private:
    // Character Editing
    void EditCharacterName(Character& character);

    // Resource Stat Editing
    void EditResourceStats(Character& character);
    void EditResourceStat(Resource& resource, const std::string& resourceName);

    // Attribute Editing
    void EditCharacterAttributes(Character& character);
    void EditCharacterAttribute(Character& character, int selection);

    // Resource Management
    void ModifyResource(Resource& resource, const std::string& resourceName);

    // Fields
    ConsoleUI& consoleUI_;
};