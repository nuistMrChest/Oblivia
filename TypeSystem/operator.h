// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Operator spelling, precedence, arity and associativity.
#ifndef OPERATOR_H
#define OPERATOR_H

#include <iostream>
#include <string>

namespace Oblivia
{
/// Operation represented by an operator token.
enum class Operator
{
    NotOperator,

    Addition,
    Subtraction,
    Multiplication,
    Division,
    Modulo,
    Assignment,
    Equality,
    Inequality,
    GreaterThan,
    LessThan,
    GreaterThanOrEqualTo,
    LessThanOrEqualTo,
    And,
    Or,
    Not,
    ElementIndexing,
    AttributeDereferencing,
    AdditionAssignment,
    SubtractionAssignment,
    MultiplicationAssignment,
    DivisionAssignment,
    ModuloAssignment
};

/// Write the printable representation to os and return the stream.
std::ostream &operator<<(std::ostream &os, Operator a);

/// Decode a source spelling or return Operator::NotOperator.
Operator toOperator(const std::string &a);

/// Return one for negation, two for binary operators and minus one for NotOperator.
int getArity(const Operator &a);

/// Return the binding priority. Higher numbers bind more tightly.
int getPrecedence(const Operator &a);

/// Direction for grouping operators of equal precedence.
enum class Associativity
{
    Right,
    Left
};

/// Group negation and assignments from the right and other operators from the left.
Associativity getAssociativity(const Operator &a);
} // namespace Oblivia

#endif
