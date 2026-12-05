#include "TestingSandbox.h"
#include <iostream>
#include <exception>

int main()
{
    try
    {
        TestingSandbox sandbox;
        sandbox.Run();
    }
    catch (const std::exception& exception)
    {
        std::cout << std::endl;
        std::cout << "Application Error: " << exception.what() << std::endl;
        return 1;
    }

    return 0;
}