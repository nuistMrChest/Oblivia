// Copyright (c) 2026 MrChest
// Licensed under the MIT License

#include "../function_call.h"
#include "../../Expression/expression.h"
#include "../../Situation/situation.h"

namespace Oblivia
{
FunctionCall::FunctionCall()
{
    type = Type::FunctionCall;
}

FunctionCall::FunctionCall(const std::string &n, const std::vector<Expression> &as) : arguments(as), name(n)
{
    type = Type::FunctionCall;
}

void FunctionCall::print(std::ostream &os) const
{
    os << name;
}

Situation FunctionCall::call(Expression &res)
{
    // !function! 逐层解析目标引用并检测环，拒绝失效引用、null 和非函数目标。
    // !function! 在调用者环境中求出实参并按位置保存，通过最终函数对象的 call() 分派。
    return Situation::Test;
}
} // namespace Oblivia
