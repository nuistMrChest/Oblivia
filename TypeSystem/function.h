// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Callable values for internal functions and external programs.
#ifndef FUNCTION_H
#define FUNCTION_H

#include "value.h"
#include <memory>
#include <string>
#include <vector>

namespace Oblivia
{
struct Token;
class Statement;
enum class Situation;
/// Polymorphic callable value. Names belong to bindings, not to functions.
class Function : public Value
{
  public:
    /// Initialize the common function tag.
    Function()
    {
        type = Type::Function;
    }
    /// Release the concrete object through its base interface.
    virtual ~Function() = default;
    /// Return a separately owned function preserving the concrete callable type.
    virtual std::unique_ptr<Function> clone() const = 0;
    /// Invoke the callable with arguments already evaluated by the caller.
    /// @param args Owned value tokens in source order.
    /// @param level Caller scope for dynamic lookup.
    /// @param[out] out Result token on success.
    /// @return Interpreter status. External program failures are encoded in the result array.
    virtual Situation call(const std::vector<Token> &args, size_t level, Token &out) const = 0;
    /// Compare definitions without executing either function.
    virtual bool equals(const Function &other) const = 0;
    /// Write the function label to os without invoking the function.
    void print(std::ostream &os) const override;
};

/// Internal function with a shared read-only definition and a fresh frame per call.
class Inner : public Function
{
    std::vector<std::string> parameters;
    std::shared_ptr<const Statement> body;

  public:
    /// Retain parameter names and a read-only statement for rebuilding each call.
    Inner(const std::vector<std::string> &names, std::shared_ptr<const Statement> code);
    /// Return a separately owned function preserving the concrete callable type.
    std::unique_ptr<Function> clone() const override;
    /// @copydoc Function::call
    Situation call(const std::vector<Token> &args, size_t level, Token &out) const override;
    /// Compare body tokens, ignoring parameter lists and declaration names.
    bool equals(const Function &other) const override;
};

/// External function launching a new process per call and returning an array.
class Outer : public Function
{
    std::vector<std::string> spelling;
    std::string path;
    std::vector<std::string> arguments;

  public:
    /// Extract program and arguments from a validated external declaration.
    explicit Outer(const std::vector<Token> &definition);
    /// Return a separately owned function preserving the concrete callable type.
    std::unique_ptr<Function> clone() const override;
    /// @copydoc Function::call
    Situation call(const std::vector<Token> &args, size_t level, Token &out) const override;
    /// Compare program and argument spellings without spawning a process.
    bool equals(const Function &other) const override;
};
} // namespace Oblivia

#endif
