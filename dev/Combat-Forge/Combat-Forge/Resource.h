#pragma once

// Provides the base functionality for all character resources.
// Manages current values, maximum values, and regeneration rates.
// Provides functions to consume, restore, and regenerate resources while maintaining valid values.

class Resource
{
public:
    //============================================================================================================================================================
    //================================ CONSTRUCTORS ==============================================================================================================
    //============================================================================================================================================================

    // Default Constructor
    Resource() :
        currentValue_(100.0f),
        maxValue_(100.0f),
        regenRate_(0.0f)
    {}

    // Overloaded Constructor
    Resource(float currentValue, float maxValue, float regenRate) :
        currentValue_(currentValue),
        maxValue_(maxValue),
        regenRate_(regenRate)
    {
        ClampResource();
    }

    //============================================================================================================================================================
    //============================== GETTERS AND SETTERS =========================================================================================================
    //============================================================================================================================================================

    // Getters
    float GetCurrentValue() const { return currentValue_; }
    float GetMaxValue() const { return maxValue_; }
    float GetRegenRate() const { return regenRate_; }

    float GetPercentage() const
    {
        // Prevent Division by Zero
        if (maxValue_ <= 0.0f)
        {
            return 0.0f;
        }

        return currentValue_ / maxValue_;
    }

    // Setters
    void SetCurrentValue(float currentValue)
    {
        currentValue_ = currentValue;
        ClampResource();
    }

    void SetMaxValue(float maxValue)
    {
        maxValue_ = maxValue;
        ClampResource();
    }

    void SetRegenRate(float regenRate)
    {
        regenRate_ = regenRate;
        ClampResource();
    }

    //============================================================================================================================================================
    //============================== RESOURCE MANAGEMENT =========================================================================================================
    //============================================================================================================================================================

    // Resource Modification
    void ModifyResource(float amount)
    {
        SetCurrentValue(currentValue_ + amount);
    }

    // Resource Consumption
    bool CanConsumeResource(float amount) const
    {
        // Check if the Requested Amount Is Valid and Available
        return amount >= 0.0f && currentValue_ >= amount;
    }

    bool ConsumeResource(float amount)
    {
        // Check if Enough Resources Are Available
        if (!CanConsumeResource(amount))
        {
            return false;
        }

        // Consume the Requested Amount
        ModifyResource(-amount);

        return true;
    }

    // Resource Restoration
    void RestoreResource(float amount)
    {
        // Prevent Negative Restoration
        if (amount <= 0.0f)
        {
            return;
        }

        ModifyResource(amount);
    }

    // Resource Regeneration (Action-Based)
    void RegenerateResource()
    {
        // Restore Resources Whenever Regeneration Is Triggered
        RestoreResource(regenRate_);
    }

    // Resource Regeneration (Time-Based)
    // Future Implementation for Delta Time Regeneration
    // void RegenerateResource(float deltaTime)
    // {
    //     // Prevent Invalid Regeneration Time
    //     if (deltaTime <= 0.0f)
    //     {
    //         return;
    //     }
    //
    //     RestoreResource(regenRate_ * deltaTime);
    // }

    // Resource Checks
    bool IsEmpty() const { return currentValue_ <= 0.0f; }
    bool IsFull() const { return currentValue_ >= maxValue_; }

private:
    //============================================================================================================================================================
    //============================== RESOURCE VALIDATION =========================================================================================================
    //============================================================================================================================================================

    void ClampResource()
    {
        // Prevent Negative Maximum Values
        if (maxValue_ < 0.0f)
        {
            maxValue_ = 0.0f;
        }

        // Prevent Negative Current Values
        if (currentValue_ < 0.0f)
        {
            currentValue_ = 0.0f;
        }

        // Prevent Current Values Exceeding Maximum
        if (currentValue_ > maxValue_)
        {
            currentValue_ = maxValue_;
        }

        // Prevent Negative Regeneration Rates
        if (regenRate_ < 0.0f)
        {
            regenRate_ = 0.0f;
        }
    }

    // Resource Fields
    float currentValue_;
    float maxValue_;
    float regenRate_;
};