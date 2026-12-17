// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Interpreter status codes and printable diagnostics.
#ifndef SITUATION_H
#define SITUATION_H

#include <iostream>

namespace Oblivia
{
/// Status propagated by the lexer, parser and runtime. Success indicates normal completion.
enum class Situation
{
    Test, ///< Legacy placeholder status.

    Success, ///< Operation completed normally.

    BadToken,          ///< Unexpected token.
    FailedCalaulation, ///< Evaluation did not produce exactly one value.
    BadStatement,      ///< Invalid statement syntax or control context.
    BuildFailed,       ///< Statement construction failed.
    FailedReverse,     ///< Cannot convert the expression to postfix form.
    BadUnaryOperator,  ///< Unknown unary operator.
    NotCalcutalable,   ///< Operands do not support this calculation.
    VariableNotFound,  ///< No binding is visible for this name.
    NotValue,          ///< A value is missing or its storage expired.
    BadBinaryOperator, ///< Unknown binary operator.
    NotAssignable,     ///< Destination is not writable.
    NotAssigner,       ///< Source cannot be assigned to the destination.
    NotArray,          ///< Indexing requires an array or string.
    BadIndexing,       ///< Invalid size, subscript or missing indexed slot.
    NotObject,         ///< Field access requires an object.
    BadAttribute,      ///< Invalid field selector.
    BadString,         ///< String literal is unterminated.
    BadLiteral,        ///< Invalid literal.
    BadObjectLiteral,  ///< Invalid object literal.
    BadArrayLiteral,   ///< Invalid array literal.
    NotBoolean,        ///< Condition does not resolve to a number.
    UnlinkedElse,      ///< Alternative has no matching conditional.

    NotString,       ///< A string was required.
    IlegalStatement, ///< Invalid dynamically supplied statement.

    BadEscape, ///< Unknown or incomplete escape sequence.

    NotOwner,   ///< Operation requires persistent storage.
    NotMovable, ///< The requested transfer would be invalid.

    UsedIdentifier, ///< Duplicate name at the same scope level.

    AttributeExist,   ///< Field already exists.
    BadAttributeName, ///< A field name must be an identifier.
    BadPath,          ///< Invalid path or file open failure.
    FileReadError,    ///< Failed while reading a file.
    FileWriteError,   ///< Failed while writing or closing a file.
    UnpairedParen,    ///< Mismatched parentheses.
    BadExpression,    ///< Invalid expression syntax.

    BadFunctionCall, ///< Invalid call target or process communication failure.
    BadArgument      ///< Invalid arguments or escaping local reference.
};

/// Write the printable representation to os and return the stream.
std::ostream &operator<<(std::ostream &os, const Situation &a);
} // namespace Oblivia

#endif
