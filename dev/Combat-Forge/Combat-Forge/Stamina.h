#pragma once

#include "Resource.h"

// Represents a character's stamina resource.
// Provides a check for whether stamina is exhausted.

class Stamina : public Resource
{
public:
    // Constructors
    Stamina() : Resource(100.0f, 100.0f, 10.0f)
    {}

    Stamina(float currentValue, float maxValue, float regenRate) :
        Resource(currentValue, maxValue, regenRate)
    {}

    // Stamina Checks
    bool IsExhausted() const { return IsEmpty(); }
};