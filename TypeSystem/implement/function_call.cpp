// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "../function_call.h"
#include "../../Expression/expression.h"

namespace Oblivia
{
FunctionCall::FunctionCall()
{
    type = Type::FunctionCall;
}

void FunctionCall::print(std::ostream &os) const
{
    os << "FunctionCall";
}

Situation FunctionCall::call(Token &res, size_t level) const
{
    Expression callee = *target;
    callee.scope_level = level;
    auto status = callee.calculate();
    if (status != Situation::Success)
        return status;
    if (getTrueType(callee.v, level) != Type::Function)
        return Situation::BadFunctionCall;
    // Keep the selected function alive if an argument replaces its binding.
    auto fn = std::get<std::shared_ptr<Function>>(getTrueValueTypeRef(callee.v, level).v);
    Tokens values;
    for (auto argument : arguments)
    {
        argument.scope_level = level;
        status = argument.calculate();
        if (status != Situation::Success)
            return status;
        values.push_back(snapshot(argument.v, level));
    }
    return fn->call(values, level, res);
}
} // namespace Oblivia
