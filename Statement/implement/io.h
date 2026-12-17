// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Shared syntax and path evaluation for print and scan.
#pragma once
#include "../statement.h"
#include <algorithm>

namespace Oblivia
{
/// Split a statement into its value or destination, optional path and write mode.
struct IOOperands
{
    Tokens operand;      ///< Value to print or destination to scan.
    Tokens path;         ///< Empty for standard streams.
    bool append = false; ///< True only for a trailing append clause.

    /// Require two nonempty expressions when a file clause is present.
    bool parse(const Tokens &tokens, StatementType type)
    {
        const bool writing = type == StatementType::Print;
        if (tokens.size() < 3 || tokens.front().str != (writing ? "print" : "scan") ||
            tokens.back().type != TokenType::SemiColon)
            return false;
        auto first = tokens.begin() + 1;
        auto end = tokens.end() - 1;
        auto separator = std::find_if(first, end, [](const Token &t) { return t.type == TokenType::IOKeyword; });
        operand.assign(first, separator);
        if (separator == end)
            return isExpression(operand);
        if (separator->str != (writing ? "to" : "from"))
            return false;
        if (writing && (end - 1)->type == TokenType::IOKeyword && (end - 1)->str == "append")
        {
            append = true;
            --end;
        }
        path.assign(separator + 1, end);
        return isExpression(operand) && isExpression(path);
    }
};

/// Evaluate the path once and reject embedded NULs before calling the filesystem.
inline Situation evaluatePath(Expression &path, std::string &filename)
{
    auto status = path.calculate();
    if (status != Situation::Success)
        return status;
    if (getTrueType(path.v, path.scope_level) != Type::String)
        return Situation::NotString;
    filename = getString(path.v, path.scope_level).getCont();
    return filename.find('\0') == std::string::npos ? Situation::Success : Situation::BadPath;
}
} // namespace Oblivia
