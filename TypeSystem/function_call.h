// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#ifndef FUNCTION_CALL_H
#define FUNCTION_CALL_H

#include "value.h"
#include <memory>
#include <string>
#include <vector>

namespace Oblivia
{
class Expression;
struct Token;
enum class Situation;

struct ValueType;
class Number;

class FunctionCall : public Value
{
  public:
    std::shared_ptr<const Expression> target;
    std::vector<Expression> arguments;
    Situation call(Token &res, size_t level) const;

    FunctionCall();

    void print(std::ostream &os) const;
};
} // namespace Oblivia

#endif
