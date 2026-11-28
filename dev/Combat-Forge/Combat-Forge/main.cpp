#include <iostream>
#include "Resource.h"

int main()
{
    Resource testResource(100.0f, 100.0f, 5.0f);

    std::cout << std::boolalpha;

    // Test Starting Resource
    std::cout << "Starting Resource: "
        << testResource.GetCurrentValue() << '\n';

    // Test Successful Consumption
    std::cout << "Consume 30: "
        << testResource.ConsumeResource(30.0f) << '\n';

    std::cout << "Current Resource: "
        << testResource.GetCurrentValue() << '\n';

    // Test Failed Consumption
    std::cout << "Consume 100: "
        << testResource.ConsumeResource(100.0f) << '\n';

    std::cout << "Current Resource: "
        << testResource.GetCurrentValue() << '\n';

    // Test Restoration
    testResource.RestoreResource(10.0f);

    std::cout << "After Restoration: "
        << testResource.GetCurrentValue() << '\n';

    // Test First Regeneration Trigger
    testResource.RegenerateResource();

    std::cout << "After First Regeneration: "
        << testResource.GetCurrentValue() << '\n';

    // Test Second Regeneration Trigger
    testResource.RegenerateResource();

    std::cout << "After Second Regeneration: "
        << testResource.GetCurrentValue() << '\n';

    // Test Regeneration Clamping
    testResource.SetCurrentValue(98.0f);
    testResource.RegenerateResource();

    std::cout << "After Regeneration Clamp: "
        << testResource.GetCurrentValue() << '\n';

    return 0;
}