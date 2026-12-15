// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Common type tags and stream output for runtime values.
#ifndef VALUE_H
#define VALUE_H

#include <iostream>

/// Lexer, runtime and execution interfaces of the Oblivia interpreter.
namespace Oblivia
{
/// Runtime type tag, including the null value and deferred calls.
enum class Type
{
    Null,

    Number,
    Array,
    Function,
    Object,
    String,
    Reference,

    FunctionCall
};

/// Write the printable representation to os and return the stream.
std::ostream &operator<<(std::ostream &os, const Type &a);

/// Common runtime tag and printable representation.
class Value
{
  protected:
    /// Type tag initialized by each concrete value.
    Type type;

  public:
    /// Return the stored type tag without following references.
    Type getType() const;
    /// Write the value to os without appending a newline.
    virtual void print(std::ostream &os) const = 0;
};

/// Write the printable representation to os and return the stream.
std::ostream &operator<<(std::ostream &os, const Value &a);
} // namespace Oblivia

#endif
