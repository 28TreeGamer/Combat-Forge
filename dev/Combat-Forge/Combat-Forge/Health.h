#pragma once
#include "Resource.h"
class Health :
    public Resource
{
public:
    // Default Constructor
    Health();

    // Parameterized Constructor
    Health(float currentValue_, float maxValue_, float regenRate_);

    // Health Checks
    bool IsAlive() const;
    bool IsDefeated() const;
};

