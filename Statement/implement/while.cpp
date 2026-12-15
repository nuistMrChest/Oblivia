// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "../statement.h"
#include <iostream>

namespace Oblivia
{
While::While()
{
    type = StatementType::While;
    scope_level = 0;
    tokens = Tokens();
    d = nullptr;
    j = Expression();
}

While::While(size_t l, const Tokens &t)
{
    type = StatementType::While;
    scope_level = l;
    tokens = t;
    d = nullptr;
    j = Expression();
    this->build();
}

bool While::isLegal(const Tokens &t)
{
    if (t.size() < 4)
        return false;
    if (t[0].str != "while")
        return false;
    int i = 1;
    Tokens tmp;
    while (i < t.size() && t[i].type != TokenType::Colon)
    {
        tmp.push_back(t[i]);
        i++;
    }
    if (i == t.size())
        return false;
    if (t[i].type != TokenType::Colon)
        return false;
    if (!isExpression(tmp))
        return false;
    Tokens sub = t;
    sub.erase(sub.begin(), sub.begin() + i + 1);
    return isStatement(sub);
}

Situation While::execute(Expression &ret, ExecuteResult &result, bool included)
{
    result = ExecuteResult::Other;
    while (true)
    {
        auto status = j.calculate();
        if (status != Situation::Success)
            return status;
        bool run;
        status = j.getBool(run);
        if (status != Situation::Success || !run)
            return status;
        ScopeGuard guard(scope_level + 1);
        ExecuteResult signal = ExecuteResult::Other;
        status = d->execute(ret, signal);
        if (status != Situation::Success)
            return status;
        if (signal == ExecuteResult::Return)
        {
            result = signal;
            return status;
        }
        if (signal == ExecuteResult::EndLoop)
            return status;
    }
}

Situation While::build()
{
    int i = 1;
    Tokens jt;
    while (i < tokens.size() && tokens[i].type != TokenType::Colon)
    {
        jt.push_back(tokens[i]);
        i++;
    }
    j = Expression(jt, scope_level);
    Tokens tmp = tokens;
    tmp.erase(tmp.begin(), tmp.begin() + i + 1);
    return buildStatement(d, scope_level + 1, tmp);
}
} // namespace Oblivia
