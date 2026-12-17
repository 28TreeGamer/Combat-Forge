#pragma once

#include "Resource.h"

// Represents a character's health resource.
// Provides checks for whether a character is alive or defeated.

class Health : public Resource
{
public:
    // Constructors
    Health() : Resource(100.0f, 100.0f, 0.0f)
    {}

    Health(float currentValue, float maxValue, float regenRate) :
        Resource(currentValue, maxValue, regenRate)
    {}

    // Health Checks
    bool IsAlive() const { return !IsEmpty(); }
    bool IsDefeated() const { return IsEmpty(); }
};