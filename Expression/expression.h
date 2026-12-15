// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Expression validation, evaluation and access to live storage.
#ifndef EXPRESSION_H
#define EXPRESSION_H

#include "../Tokenize/tokenize.h"
#include "../TypeSystem/type_system.h"
#include <iostream>
#include <vector>

namespace Oblivia
{
/// Follow borrowed slots without copying. Return nullptr for a cycle or missing target.
ValueType *resolve(ValueType *v);
/// Copy a value into a token that owns its storage. Reference copies still borrow the original target.
Token snapshot(const Token &a, size_t level);
/// Validate operand order and grouping without looking up names or executing calls.
bool isExpression(const Tokens &a);
/// Copy the stored value or literal without following a reference.
ValueType getValueType(const Token &a, size_t level);
/// Access the original slot. The token must denote a live location.
ValueType &getValueTypeRef(Token &a, size_t level);
/// Read the stored tag before dereferencing. Validate names before treating Null as a literal.
Type getType(const Token &a, size_t level);
/// Access the tag of a live writable location.
Type &getTypeRef(Token &a, size_t level);
/// Copy the value reached by following valid reference links.
ValueType getTrueValueType(const Token &a, size_t level);
/// Access the final slot of a live acyclic reference chain or a direct location.
ValueType &getTrueValueTypeRef(Token &a, size_t level);
/// Return the terminal tag for a valid chain, otherwise the stored tag.
Type getTrueType(const Token &a, size_t level);
/// Access the final type tag. The token must resolve to a live slot.
Type &getTrueTypeRef(Token &a, size_t level);
/// Copy the resolved byte string. The terminal type must be String.
String getString(const Token &a, size_t level);
/// Reusable token sequence. Each calculation updates the result without rewriting the source.
class Expression
{
  private:
    Tokens t;
    bool need_calculatable;

  public:
    /// Result of the last successful calculation. A location token may still alias live storage.
    Token v;
    /// Dynamic scope level for name lookup.
    size_t scope_level;
    /// Retain tokens for repeated evaluation at scope level l.
    Expression(const Tokens &a, size_t l);

    /// Create a default Expression instance.
    Expression();
    /// Copy the expression value.
    Expression(const Expression &a);

    /// Replace the stored value and return this instance.
    const Expression &operator=(const Expression &a);

    /// Evaluate calls once for this pass and then apply operators. Read v only on success.
    Situation calculate();
    /// Write the printable representation to os and return the stream.
    friend std::ostream &operator<<(std::ostream &os, const Expression &a);

    /// Set res from a numeric result or return Situation::NotBoolean.
    Situation getBool(bool &res);
};
} // namespace Oblivia

#endif
