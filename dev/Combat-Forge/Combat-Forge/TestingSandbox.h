#pragma once
#include <vector>
#include "Character.h"
#include "ConsoleUI.h"

class TestingSandbox
{
public:
    TestingSandbox();

    void Run();

private:
    ConsoleUI consoleUI_;
    std::vector<Character> characters_;
    bool isRunning_;
};