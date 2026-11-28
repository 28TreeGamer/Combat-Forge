#pragma once
#include "Resource.h"
class Stamina :
    public Resource
{
public:
    // Default Constructor
    Stamina();

    // Overloaded Constructor
    Stamina(float currentValue_, float maxValue_, float regenRate_);

    // Stamina Checks
    bool IsExhausted() const;
};

