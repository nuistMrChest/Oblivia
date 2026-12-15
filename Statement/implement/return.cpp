// Copyright (c) 2026 MrChest
// Licensed under the MIT License

#include "../statement.h"

namespace Oblivia
{
Return::Return()
{
    type = StatementType::Return;
    scope_level = 0;
    tokens = Tokens();
    ret_val = Expression();
}

Return::Return(size_t l, const Tokens &t)
{
    type = StatementType::Return;
    scope_level = l;
    tokens = t;
    ret_val = Expression();
    this->build();
}

bool Return::isLegal(const Tokens &t)
{
    if (t.size() < 2)
        return false;
    if (t[0].str != "return")
        return false;
    if (t[t.size() - 1].type != TokenType::SemiColon)
        return false;
    Tokens tmp = t;
    tmp.pop_back();
    tmp.erase(tmp.begin());
    return tmp.empty() || isExpression(tmp);
}

static bool safeToReturn(ValueType &value)
{
    if (*value.holderType == Type::Array)
    {
        auto &arr = value.Arr();
        for (int i = 0; i < arr.getLength(); ++i)
            if (!safeToReturn(arr.visitValue(i).as))
                return false;
    }
    else if (*value.holderType == Type::Object)
    {
        auto &obj = value.Obj();
        for (auto &[name, index] : obj.getIndex)
            if (!safeToReturn(obj.visitAttribute(name).as))
                return false;
    }
    else if (*value.holderType == Type::Reference)
    {
        if (!resolve(&value))
            return false;
        auto target = &value;
        while (*target->holderType == Type::Reference)
        {
            target = target->Ref().ref;
            for (auto &[key, var] : Variable::variables)
                if (key.level >= Variable::frames.back() && contains(var->as, target))
                    return false;
        }
    }
    return true;
}

Situation Return::execute(Expression &ret, ExecuteResult &result, bool)
{
    if (Variable::frames.empty())
        return Situation::BadStatement;
    if (tokens.size() == 2)
    {
        ret.v.type = TokenType::Number;
        ret.v.as.v = Number(0);
    }
    else
    {
        auto status = ret_val.calculate();
        if (status != Situation::Success)
            return status;
        if (getType(ret_val.v, scope_level) == Type::Function)
            return Situation::BadArgument;
        ret.v = snapshot(ret_val.v, scope_level);
        if (!safeToReturn(ret.v.storage->as))
            return Situation::BadArgument;
    }
    result = ExecuteResult::Return;
    return Situation::Success;
}

Situation Return::build()
{
    Tokens tmp = tokens;
    tmp.pop_back();
    tmp.erase(tmp.begin());
    ret_val = Expression(tmp, scope_level);
    return Situation::Success;
}
} // namespace Oblivia
