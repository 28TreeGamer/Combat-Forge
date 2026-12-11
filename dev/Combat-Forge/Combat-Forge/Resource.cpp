#include "Resource.h"

// Provides the base functionality for all character resources.
// Manages current values, maximum values, and regeneration rates.
// Provides functions to consume, restore, and regenerate resources while maintaining valid values.

// Default Constructor
Resource::Resource() : 
    currentValue(100.0f),
    maxValue(100.0f),
    regenRate(0.0f)
{}

// Overloaded Constructor
Resource::Resource(float currentValue_, float maxValue_, float regenRate_) : 
    currentValue(currentValue_),
    maxValue(maxValue_),
    regenRate(regenRate_)
{
    ClampResource();
}

// Getters
float Resource::GetCurrentValue() const { return currentValue; }
float Resource::GetMaxValue() const { return maxValue; }
float Resource::GetRegenRate() const { return regenRate; }
float Resource::GetPercentage() const
{
    // Prevent division by zero
    if (maxValue <= 0.0f)
    {
        return 0.0f;
    }
    return currentValue / maxValue;
}

// Setters
void Resource::SetCurrentValue(float currentValue_)
{
    currentValue = currentValue_;
    ClampResource();
}

void Resource::SetMaxValue(float maxValue_)
{
    maxValue = maxValue_;
    ClampResource();
}

void Resource::SetRegenRate(float regenRate_)
{
    regenRate = regenRate_;
    ClampResource();
}

// Resource Modification
void Resource::ModifyResource(float amount_)
{
    SetCurrentValue(currentValue + amount_);
}

// Resource Consumption
bool Resource::CanConsumeResource(float amount_) const
{
    // Check if the requested amount is valid and available
    return amount_ >= 0.0f && currentValue >= amount_;
}

bool Resource::ConsumeResource(float amount_)
{
    // Check if enough resources are available
    if (!CanConsumeResource(amount_))
    {
        return false;
    }

    // Consume the requested amount
    ModifyResource(-amount_);

    return true;
}

// Resource Restoration
void Resource::RestoreResource(float amount_)
{
    // Prevent negative restoration
    if (amount_ <= 0.0f)
    {
        return;
    }

    ModifyResource(amount_);
}

// Resource Regeneration (Action-Based)
void Resource::RegenerateResource()
{
    // Restore resources whenever regeneration is triggered
    RestoreResource(regenRate);
}


// Resource Regeneration (Time-Based)
// Future implementation for Delta Time regeneration
//void Resource::RegenerateResource(float deltaTime_)
//{
//    // Prevent invalid regeneration time
//    if (deltaTime_ <= 0.0f)
//    {
//        return;
//    }
//    RestoreResource(regenRate * deltaTime_);
//}


// Resource Checks
bool Resource::IsEmpty() const
{
    return currentValue <= 0.0f;
}

bool Resource::IsFull() const
{
    return currentValue >= maxValue;
}

// Resource Validation
void Resource::ClampResource()
{
    // Prevent negative maximum values
    if (maxValue < 0.0f)
    {
        maxValue = 0.0f;
    }

    // Prevent negative current values
    if (currentValue < 0.0f)
    {
        currentValue = 0.0f;
    }

    // Prevent current values exceeding maximum
    if (currentValue > maxValue)
    {
        currentValue = maxValue;
    }

    // Prevent negative regeneration rates
    if (regenRate < 0.0f)
    {
        regenRate = 0.0f;
    }
}