// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "../function.h"
#include "../../Process/process.h"
#include "../../Statement/statement.h"
#include <algorithm>
#include <sstream>

namespace Oblivia
{
void Function::print(std::ostream &os) const
{
    os << "Function";
}

Inner::Inner(const Words &names, std::shared_ptr<const Statement> code) : parameters(names), body(std::move(code))
{
}

Outer::Outer(const Tokens &definition) : path(definition[2].as.str().getCont())
{
    for (size_t i = 2; i + 1 < definition.size(); ++i)
    {
        spelling.push_back(definition[i].str);
        if (i > 2)
            arguments.push_back(definition[i].as.str().getCont());
    }
}

std::unique_ptr<Function> Inner::clone() const
{
    return std::make_unique<Inner>(*this);
}

std::unique_ptr<Function> Outer::clone() const
{
    return std::make_unique<Outer>(*this);
}

bool Inner::equals(const Function &other) const
{
    auto rhs = dynamic_cast<const Inner *>(&other);
    return rhs && std::ranges::equal(body->tokens, rhs->body->tokens,
                                     [](const Token &a, const Token &b) { return a.type == b.type && a.str == b.str; });
}

bool Outer::equals(const Function &other) const
{
    auto rhs = dynamic_cast<const Outer *>(&other);
    return rhs && spelling == rhs->spelling;
}

Situation Inner::call(const Tokens &args, size_t level, Token &out) const
{
    if (args.size() != parameters.size())
        return Situation::BadArgument;
    // A frame occupies levels above its caller. Rebuild mutable expressions for recursion.
    ScopeGuard guard(level + 1);
    Variable::frames.push_back(level + 1);
    struct FrameExit
    {
        ~FrameExit()
        {
            Variable::frames.pop_back();
        }
    } frame;
    for (size_t i = 0; i < args.size(); ++i)
    {
        auto param = new Variable(level + 1, parameters[i]);
        param->as = args[i].storage->as;
    }
    std::unique_ptr<Statement> code;
    auto status = buildStatement(code, level + 1, body->tokens);
    if (status != Situation::Success)
        return status;
    Expression ret;
    ExecuteResult signal = ExecuteResult::Other;
    status = code->execute(ret, signal);
    if (status != Situation::Success)
        return status;
    if (signal == ExecuteResult::Return)
        out = ret.v;
    else if (signal == ExecuteResult::Other)
    {
        out.type = TokenType::Number;
        out.as.v = Number(0);
    }
    else
        return Situation::BadStatement;
    return Situation::Success;
}

Situation Outer::call(const Tokens &args, size_t level, Token &out) const
{
    std::ostringstream input;
    for (auto &arg : args)
    {
        auto value = resolve(&arg.storage->as);
        if (!value)
            return Situation::BadArgument;
        if (*value->holderType == Type::Number)
            input << value->Num();
        else if (*value->holderType == Type::String)
        {
            auto &text = value->Str().getCont();
            if (text.find_first_of("\r\n") != std::string::npos)
                return Situation::BadArgument;
            input << text;
        }
        else
            return Situation::BadArgument;
        input << '\n';
    }
    ProcessResult result;
    auto status = runProcess(path, arguments, input.str(), result);
    bool failed = status != Situation::Success || result.exitCode != 0;
    Words lines;
    if (failed)
    {
        if (result.error.empty())
            result.error = result.diagnostic;
        if (result.error.empty())
            result.error = "Exit code " + std::to_string(result.exitCode);
        lines = {"", result.error};
    }
    else
    {
        std::cerr << result.error;
        auto &text = result.output;
        for (size_t start = 0; start < text.size();)
        {
            auto end = text.find('\n', start);
            if (end == std::string::npos)
            {
                lines.push_back(text.substr(start));
                break;
            }
            size_t size = end - start;
            if (size && text[end - 1] == '\r')
                --size;
            lines.push_back(text.substr(start, size));
            start = end + 1;
        }
    }
    auto array = std::make_unique<Array>(lines.size());
    for (size_t i = 0; i < lines.size(); ++i)
    {
        auto &slot = array->visitValue(i).as;
        if (failed && !i)
            slot.v = std::monostate{};
        else
            slot.v = std::make_unique<String>(lines[i]);
        slot.sync();
    }
    out.type = TokenType::Value;
    out.storage = std::make_shared<Variable>();
    out.storage->as.v = std::move(array);
    out.storage->as.sync();
    return Situation::Success;
}
} // namespace Oblivia
