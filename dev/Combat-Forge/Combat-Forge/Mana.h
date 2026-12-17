#pragma once

#include "Resource.h"

// Represents a character's mana resource.
// Provides a check for whether mana is depleted.

class Mana : public Resource
{
public:
    // Constructors
    Mana() : Resource(100.0f, 100.0f, 5.0f)
    {}

    Mana(float currentValue, float maxValue, float regenRate) :
        Resource(currentValue, maxValue, regenRate)
    {}

    // Mana Checks
    bool IsDepleted() const { return IsEmpty(); }
};