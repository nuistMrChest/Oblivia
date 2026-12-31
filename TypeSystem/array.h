// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Fixed-size heterogeneous arrays and addressable element slots.
#ifndef ARRAY_H
#define ARRAY_H

#include "function.h"
#include "number.h"
#include "value.h"
#include "variable.h"
#include <memory>
#include <variant>
#include <vector>

namespace Oblivia
{
class Array;
class Object;
class String;

/// Addressable slot in an array. Its address is stable until the owning array replaces it.
class ArrayElement : public Calculatable
{
  private:
    const size_t index;
    const Array *father;

  public:
    /// Current type or dispatch tag.
    Type type;
    /// Return the stored type tag without following references.
    Type getType() const;
    /// Storage associated with this slot.
    ValueType as{type, calculatable};
    /// Create a default ArrayElement instance.
    ArrayElement();
    /// Create a slot at position i in f, initialized to null.
    ArrayElement(const Array &f, size_t i);
    /// Create a slot at position i in f, copying the supplied value.
    ArrayElement(const Array &f, size_t i, const Number &a);
    /// Create a slot at position i in f, copying the supplied value.
    ArrayElement(const Array &f, size_t i, const std::unique_ptr<Array> &a);
    /// Create a slot at position i in f, copying the supplied value.
    ArrayElement(const Array &f, size_t i, const std::unique_ptr<Object> &a);
    /// Create a slot at position i in f, copying the supplied value.
    ArrayElement(const Array &f, size_t i, const std::unique_ptr<String> &a);
    /// Create a slot at position i in f, copying the supplied value.
    ArrayElement(const Array &f, size_t i, const std::unique_ptr<Reference> &a);
    /// Create a slot at position i in f, copying the supplied value.
    ArrayElement(const Array &f, size_t i, const std::unique_ptr<Function> &a);
    /// Replace the stored value and return this instance.
    ArrayElement &operator=(const ArrayElement &a);
    /// Compare for equality.
    Number operator==(const ArrayElement &a) const;
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    Number &getNumber();
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    const Number &getConstNumber() const;
    /// Write the printable representation to os and return the stream.
    friend std::ostream &operator<<(std::ostream &os, const ArrayElement &a);
};

/// Fixed-length collection of independently allocated slots indexed from zero.
class Array : public Value
{
  private:
    std::vector<std::unique_ptr<ArrayElement>> array;

  public:
    /// Create a default Array instance.
    Array();
    /// Allocate length slots initialized to null. Nonpositive lengths produce an empty array.
    Array(int length);
    /// Copy the array value.
    Array(const Array &a);
    /// Replace the stored value and return this instance.
    Array &operator=(const Array &a);
    /// Return the number of allocated element slots.
    int getLength();
    /// Borrow an element by zero-based index. The caller must check bounds first.
    ArrayElement &visitValue(size_t index);
    /// Compare lengths and corresponding element values.
    Number operator==(const Array &a) const;
    /// Write the elements in index order to os without appending a newline.
    void print(std::ostream &os) const;
};
} // namespace Oblivia

#endif
