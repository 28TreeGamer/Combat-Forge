#pragma once

#include <string>
#include <vector>
#include "Character.h"
#include "Resource.h"
#include "ConsoleUI.h"
#include "SaveManager.h"

// Manages changes to existing characters.
// Allows users to edit character names, resources, and attributes.
// Works with ConsoleUI and Utilities to display menus and receive user input.

class CharacterEditor
{
public:
    // Constructor
    CharacterEditor(ConsoleUI& consoleUI);

    // Character Editing
    void EditCharacter(Character& character, const std::vector<Character>& characters);

    // Resource Management
    void ManageResources(Character& character, const std::vector<Character>& characters);

private:
    // Character Editing
    void EditCharacterName(Character& character, const std::vector<Character>& characters);

    // Resource Stat Editing
    void EditResourceStats(Character& character, const std::vector<Character>& characters);
    void EditResourceStat(Resource& resource, const std::string& resourceName, const std::vector<Character>& characters);

    // Attribute Editing
    void EditCharacterAttributes(Character& character, const std::vector<Character>& characters);
    void EditCharacterAttribute(Character& character, int selection, const std::vector<Character>& characters);

    // Resource Management
    void ModifyResource(Resource& resource, const std::string& resourceName, const std::vector<Character>& characters);

    // Fields
    ConsoleUI& consoleUI_;
    SaveManager saveManager_;
};