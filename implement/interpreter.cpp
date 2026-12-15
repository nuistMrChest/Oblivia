// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "../interpreter.h"
#include "../Expression/expression.h"
#include "../Situation/situation.h"
#include "../Statement/statement.h"
#include "../Tokenize/tokenize.h"
#include "../TypeSystem/type_system.h"
#include <fstream>
#include <iostream>
#include <iterator>
#include <memory>
#include <string>

namespace Oblivia
{
void interpreter(const std::string &path)
{
    std::ifstream fin(path);
    if (!fin)
    {
        std::cout << "Path not found" << std::endl;
        return;
    }
    std::string input{std::istreambuf_iterator<char>(fin), std::istreambuf_iterator<char>()};
    Words w;
    Situation sw = tokenize(w, input);
    if (sw != Situation::Success)
    {
        std::cout << sw << std::endl;
        return;
    }
    Tokens t;
    Situation st = processToken(t, w);
    if (st != Situation::Success)
    {
        std::cout << st << std::endl;
        return;
    }
    if (!isStatement(t))
    {
        std::cout << "Ilegal Statement" << std::endl;
        return;
    }
    std::unique_ptr<Statement> stat;
    Situation sb = buildStatement(stat, 1, t);
    if (sb != Situation::Success)
    {
        std::cout << sb << std::endl;
        return;
    }
    ExecuteResult er;
    Expression ret;
    auto status = stat->execute(ret, er);
    if (status != Situation::Success)
        std::cout << status << std::endl;
}
} // namespace Oblivia
