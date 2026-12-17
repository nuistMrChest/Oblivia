// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "io.h"
#include <fstream>
#include <iostream>

namespace Oblivia
{
Scan::Scan()
{
    type = StatementType::Scan;
    scope_level = 0;
    tokens = Tokens();
}

Scan::Scan(size_t l, const Tokens &t)
{
    type = StatementType::Scan;
    scope_level = l;
    tokens = t;
    build();
}

bool Scan::isLegal(const Tokens &tokens)
{
    return IOOperands{}.parse(tokens, StatementType::Scan);
}

Situation Scan::build()
{
    IOOperands args;
    if (!args.parse(tokens, type))
        return Situation::BadStatement;
    target = Expression(args.operand, scope_level);
    if (!args.path.empty())
        path.emplace(args.path, scope_level);
    else
        path.reset();
    return Situation::Success;
}

Situation Scan::execute(Expression &ret, ExecuteResult &result, bool included)
{
    result = ExecuteResult::Other;
    // Resolve the path before taking a potentially short-lived element or field address.
    std::string filename;
    if (path)
    {
        auto status = evaluatePath(*path, filename);
        if (status != Situation::Success)
            return status;
    }
    auto &e = target;
    auto status = e.calculate();
    if (status != Situation::Success)
        return status;
    if (e.v.storage)
        return Situation::NotAssignable;
    if (e.v.type != TokenType::Identifier && e.v.type != TokenType::Variable && e.v.type != TokenType::ArrayElement &&
        e.v.type != TokenType::ObjectAttribute)
        return Situation::NotAssignable;
    std::string contents;
    if (path)
    {
        std::ifstream file(filename, std::ios::binary);
        if (!file)
            return Situation::BadPath;
        char buffer[8192];
        while (file.read(buffer, sizeof(buffer)))
            contents.append(buffer, sizeof(buffer));
        if (file.bad() || !file.eof())
            return Situation::FileReadError;
        contents.append(buffer, file.gcount());
    }
    else
        std::getline(std::cin, contents);

    getTypeRef(e.v, scope_level) = Type::String;
    ValueType &val = getValueTypeRef(e.v, scope_level);
    val.v = std::make_unique<String>(contents);
    val.sync();
    return Situation::Success;
}
} // namespace Oblivia
