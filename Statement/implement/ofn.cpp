// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "../../Tokenize/checker.h"
#include "../statement.h"

namespace Oblivia
{
OFn::OFn(size_t l, const Tokens &t)
{
    type = StatementType::OFn;
    tokens = t;
    scope_level = l;
}

bool OFn::isLegal(const Tokens &t)
{
    if (t.size() < 4 || t.front().str != "ofn" || t[1].type != TokenType::Identifier || isKeyWord(t[1].str) ||
        t.back().type != TokenType::SemiColon)
        return false;
    for (size_t i = 2; i + 1 < t.size(); ++i)
        if (t[i].type != TokenType::String)
            return false;
    return true;
}

Situation OFn::build()
{
    return isLegal(tokens) ? Situation::Success : Situation::BadStatement;
}

Situation OFn::execute(Expression &, ExecuteResult &result, bool)
{
    result = ExecuteResult::Other;
    auto &name = tokens[1].str;
    if (Variable::variables.contains({name, scope_level}))
        return Situation::UsedIdentifier;
    auto var = new Variable(scope_level, name);
    var->as.v = std::make_shared<Outer>(tokens);
    var->as.sync();
    return Situation::Success;
}
} // namespace Oblivia
