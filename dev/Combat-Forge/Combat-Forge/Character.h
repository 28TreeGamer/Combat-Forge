#pragma once
#include <string>

class Character
{
public:
    // Default Constructor
    Character();

    // Overloaded Constructor
    Character(const std::string& name_);

    // Getters
    std::string GetName() const;

    // Setters
    void SetName(const std::string& name_);

private:
    // Character Variables
    std::string name;
};

