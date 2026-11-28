#pragma once
#include "Resource.h"
class Mana :
    public Resource
{
public:
    // Default Constructor
    Mana();

    // Parameterized Constructor
    Mana(float currentValue_, float maxValue_, float regenRate_);

    // Mana Checks
    bool IsDepleted() const;
};

