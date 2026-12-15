// Copyright (c) 2026 MrChest
// Licensed under the MIT License

#include "../../Tokenize/checker.h"
#include "../../TypeSystem/function.h"
#include "../statement.h"
#include <memory>
#include <unordered_set>

namespace Oblivia
{
IFn::IFn()
{
    type = StatementType::IFn;
    scope_level = 0;
    tokens = Tokens();
}

IFn::IFn(size_t l, const Tokens &t)
{
    type = StatementType::IFn;
    scope_level = l;
    tokens = t;
    build();
}

bool IFn::isLegal(const Tokens &t)
{
    if (t.size() < 6 || t[0].str != "ifn" || t[1].type != TokenType::Identifier || isKeyWord(t[1].str) ||
        t[2].str != "(")
        return false;
    std::unordered_set<std::string> names;
    size_t i = 3;
    while (i < t.size() && t[i].str != ")")
    {
        if (t[i].type != TokenType::Identifier || isKeyWord(t[i].str) || !names.insert(t[i].str).second)
            return false;
        ++i;
        if (i < t.size() && t[i].str == ")")
            break;
        if (i >= t.size() || t[i].type != TokenType::Comma || ++i >= t.size() || t[i].str == ")")
            return false;
    }
    return i < t.size() && isStatement(Tokens(t.begin() + i + 1, t.end()));
}

Situation IFn::build()
{
    if (!isLegal(tokens))
        return Situation::BadStatement;
    name = tokens[1].str;
    arguments.clear();
    size_t i = 3;
    for (; tokens[i].str != ")"; ++i)
        if (tokens[i].type == TokenType::Identifier)
            arguments.push_back(tokens[i].str);
    std::unique_ptr<Statement> code;
    auto status = buildStatement(code, scope_level + 1, Tokens(tokens.begin() + i + 1, tokens.end()));
    body = std::move(code);
    return status;
}

Situation IFn::execute(Expression &, ExecuteResult &result, bool)
{
    result = ExecuteResult::Other;
    if (Variable::variables.contains({name, scope_level}))
        return Situation::UsedIdentifier;
    if (!body)
        return Situation::BuildFailed;
    auto var = new Variable(scope_level, name);
    var->as.v = std::make_shared<Inner>(arguments, body);
    var->as.sync();
    return Situation::Success;
}
} // namespace Oblivia
