#include "Health.h"

// Default Constructor
Health::Health()
    : Resource(100.0f, 100.0f, 0.0f)
{}

// Parameterized Constructor
Health::Health(float currentValue_, float maxValue_, float regenRate_)
    : Resource(currentValue_, maxValue_, regenRate_)
{}

// Health Checks
bool Health::IsAlive() const
{
    return !IsEmpty();
}

bool Health::IsDefeated() const
{
    return IsEmpty();
}