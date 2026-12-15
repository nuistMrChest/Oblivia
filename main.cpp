// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "./Expression/expression.h"
#include "./Situation/situation.h"
#include "./Statement/statement.h"
#include "./Tokenize/tokenize.h"
#include "./TypeSystem/type_system.h"
#include "interpreter.h"
#include "repl.h"
#include <iostream>

using namespace std;
using namespace Oblivia;

int main(int argc, char **argv)
{
    if (argc != 1 && argc != 2)
    {
        std::cout << "Too many arguments" << std::endl;
        return 0;
    }
    if (argc == 1)
        REPL();
    else if (argc == 2)
    {
        std::string path = argv[1];
        interpreter(path);
    }
    Variable::clearScope(1);
}
