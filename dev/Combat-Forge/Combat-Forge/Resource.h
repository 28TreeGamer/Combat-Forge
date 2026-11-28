#pragma once

class Resource
{
public:
    // Default Constructor
    Resource();

    // Parameterized Constructor
    Resource(float currentValue_, float maxValue_, float regenRate_);

    // Getters
    float GetCurrentValue() const;
    float GetMaxValue() const;
    float GetRegenRate() const;
    float GetPercentage() const;

    // Setters
    void SetCurrentValue(float currentValue_);
    void SetMaxValue(float maxValue_);
    void SetRegenRate(float regenRate_);

    // Resource Modification
    void ModifyResource(float amount_);

    // Resource Consumption
    bool CanConsumeResource(float amount_) const;
    bool ConsumeResource(float amount_);

    // Resource Restoration
    void RestoreResource(float amount_);

    // Resource Regeneration
    void RegenerateResource();
    // Time-Based Regeneration --- Future Implementation
    // void RegenerateResource(float deltaTime_);

    // Resource Checks
    bool IsEmpty() const;
    bool IsFull() const;

private:
    // Resource Variables
    float currentValue;
    float maxValue;
    float regenRate;

    // Resource Validation
    void ClampResource();
};