// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Unevaluated call targets and argument expressions.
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

/// A deferred call evaluated in its caller's scope on each execution.
class FunctionCall : public Value
{
  public:
    /// Expression selecting the callable at runtime.
    std::shared_ptr<const Expression> target;
    /// Arguments in source order.
    std::vector<Expression> arguments;
    /// Resolve the target once, evaluate each argument and dispatch the call.
    /// @param[out] res Returned value on success.
    /// @param level Caller scope used by the target and argument expressions.
    /// @return A lookup, argument or execution status.
    Situation call(Token &res, size_t level) const;

    /// Create an empty call node to populate during token folding.
    FunctionCall();

    /// Write the call label to os without evaluating the target or arguments.
    void print(std::ostream &os) const;
};
} // namespace Oblivia

#endif
