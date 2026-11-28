#include "Mana.h"

// Default Constructor
Mana::Mana()
    : Resource(100.0f, 100.0f, 5.0f)
{}

// Parameterized Constructor
Mana::Mana(float currentValue_, float maxValue_, float regenRate_)
    : Resource(currentValue_, maxValue_, regenRate_)
{}

// Mana Checks
bool Mana::IsDepleted() const
{
    return IsEmpty();
}