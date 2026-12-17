// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "io.h"
#include <fstream>
#include <iostream>
#include <sstream>

namespace Oblivia
{
Print::Print()
{
    type = StatementType::Print;
    scope_level = 0;
    tokens = Tokens();
    e = Expression();
}

Print::Print(size_t l, const Tokens &t)
{
    type = StatementType::Print;
    scope_level = l;
    tokens = t;
    e = Expression();
    this->build();
}

bool Print::isLegal(const Tokens &tokens)
{
    return IOOperands{}.parse(tokens, StatementType::Print);
}

Situation Print::build()
{
    IOOperands args;
    if (!args.parse(tokens, type))
        return Situation::BadStatement;
    e = Expression(args.operand, scope_level);
    if (!args.path.empty())
        path.emplace(args.path, scope_level);
    else
        path.reset();
    append = args.append;
    return Situation::Success;
}

Situation Print::execute(Expression &ret, ExecuteResult &result, bool included)
{
    result = ExecuteResult::Other;
    Situation si = e.calculate();
    if (si != Situation::Success)
        return si;
    if (getTrueType(e.v, scope_level) == Type::Reference)
        return Situation::NotValue;
    if (!path)
    {
        std::cout << e;
        return Situation::Success;
    }

    // A call in the path expression may change or invalidate the original value.
    std::ostringstream output;
    output << e;
    if (!output)
        return Situation::FileWriteError;
    std::string filename;
    si = evaluatePath(*path, filename);
    if (si != Situation::Success)
        return si;
    std::ofstream file(filename, std::ios::binary | (append ? std::ios::app : std::ios::trunc));
    if (!file)
        return Situation::BadPath;
    file << output.view();
    file.close();
    return file ? Situation::Success : Situation::FileWriteError;
}
} // namespace Oblivia
