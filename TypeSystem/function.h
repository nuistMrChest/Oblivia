// Copyright (c) 2026 MrChest
// Licensed under the MIT License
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
class Function : public Value
{
  public:
    Function()
    {
        type = Type::Function;
    }
    virtual ~Function() = default;
    virtual std::unique_ptr<Function> clone() const = 0;
    virtual Situation call(const std::vector<Token> &args, size_t level, Token &out) const = 0;
    virtual bool equals(const Function &other) const = 0;
    void print(std::ostream &os) const override;
};

class Inner : public Function
{
    std::vector<std::string> parameters;
    std::shared_ptr<const Statement> body;

  public:
    Inner(const std::vector<std::string> &names, std::shared_ptr<const Statement> code);
    std::unique_ptr<Function> clone() const override;
    Situation call(const std::vector<Token> &args, size_t level, Token &out) const override;
    bool equals(const Function &other) const override;
};

class Outer : public Function
{
    std::vector<std::string> spelling;
    std::string path;
    std::vector<std::string> arguments;

  public:
    explicit Outer(const std::vector<Token> &definition);
    std::unique_ptr<Function> clone() const override;
    Situation call(const std::vector<Token> &args, size_t level, Token &out) const override;
    bool equals(const Function &other) const override;
};
} // namespace Oblivia

#endif
