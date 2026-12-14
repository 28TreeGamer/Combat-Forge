#pragma once

#include <string>
#include "Character.h"
#include "Resource.h"
#include "ConsoleUI.h"

// Manages changes to existing characters.
// Allows users to edit character names, resources, and attributes.
// Works with ConsoleUI and Utilities to display menus and receive user input.

class CharacterEditor
{
public:
    // Constructor
    CharacterEditor(ConsoleUI& consoleUI);

    // Character Editing
    bool EditCharacter(Character& character);

    // Resource Management
    bool ManageResources(Character& character);

private:
    // Character Editing
    bool EditCharacterName(Character& character);

    // Resource Stat Editing
    bool EditResourceStats(Character& character);
    bool EditResourceStat(Resource& resource, const std::string& resourceName);

    // Attribute Editing
    bool EditCharacterAttributes(Character& character);
    bool EditCharacterAttribute(Character& character, int selection);

    // Resource Management
    bool ModifyResource(Resource& resource, const std::string& resourceName);

    // Fields
    ConsoleUI& consoleUI_;
};