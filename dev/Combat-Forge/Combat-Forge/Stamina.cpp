#include "Stamina.h"

// Default Constructor
Stamina::Stamina()
    : Resource(100.0f, 100.0f, 10.0f)
{}

// Parameterized Constructor
Stamina::Stamina(float currentValue_, float maxValue_, float regenRate_)
    : Resource(currentValue_, maxValue_, regenRate_)
{}

// Stamina Checks
bool Stamina::IsExhausted() const
{
    return IsEmpty();
}