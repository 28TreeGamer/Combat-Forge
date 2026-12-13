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