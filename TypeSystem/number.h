// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Single-precision numbers and numeric access to runtime values.
#ifndef NUMBER_H
#define NUMBER_H

#include "value.h"
#include <string>

namespace Oblivia
{
class Number;

/// Numeric access interface for values and slots that can hold numbers.
class Calculatable
{
  public:
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    virtual Number &getNumber() = 0;
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    virtual const Number &getConstNumber() const = 0;
    /// Whether numeric access is available.
    bool calculatable;
};

/// Single-precision value. Comparisons produce numeric zero or one.
class Number : public Value, public Calculatable
{
  private:
    float value;

  public:
    /// Initialize the number to zero.
    Number();
    /// Wrap a single-precision value.
    Number(float a);
    /// Copy the number value.
    Number(const Number &a);
    /// Parse a decimal spelling previously validated by the lexer.
    Number(const std::string &a);
    /// Add the two values.
    Number operator+(const Number &a);
    /// Subtract the right operand.
    Number operator-(const Number &a);
    /// Multiply the operands.
    Number operator*(const Number &a);
    /// Divide using floating-point arithmetic.
    Number operator/(const Number &a);
    /// Compute the floating-point remainder.
    Number operator%(const Number &a);
    /// Replace the stored value and return this instance.
    Number &operator=(const Number &a);
    /// Test for greater than.
    Number operator>(const Number &a);
    /// Test for less than.
    Number operator<(const Number &a);
    /// Compare for equality.
    Number operator==(const Number &a);
    /// Test for greater than or equal to.
    Number operator>=(const Number &a);
    /// Test for less than or equal to.
    Number operator<=(const Number &a);
    /// Test for inequality.
    Number operator!=(const Number &a);
    /// Compute logical conjunction as a number.
    Number operator&&(const Number &a);
    /// Compute logical disjunction as a number.
    Number operator||(const Number &a);
    /// Return numeric one for a false operand and zero otherwise.
    Number operator!();
    /// Add the two values. Store the result in this number.
    Number &operator+=(const Number &a);
    /// Subtract the right operand. Store the result in this number.
    Number &operator-=(const Number &a);
    /// Multiply the operands. Store the result in this number.
    Number &operator*=(const Number &a);
    /// Divide using floating-point arithmetic. Store the result in this number.
    Number &operator/=(const Number &a);
    /// Compute the floating-point remainder. Store the result in this number.
    Number &operator%=(const Number &a);
    /// Return the underlying single-precision number.
    float getFloatValue();
    /// Truncate to an index. The caller must check that the value is finite, nonnegative and representable.
    size_t getSizeT() const;
    /// Write the value to os without appending a newline.
    void print(std::ostream &os) const;
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    Number &getNumber();
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    const Number &getConstNumber() const;
    /// Test for a nonzero, non-NaN value.
    operator bool() const;

    /// Add the two values.
    Number operator+(const Number &a) const;
    /// Subtract the right operand.
    Number operator-(const Number &a) const;
    /// Multiply the operands.
    Number operator*(const Number &a) const;
    /// Divide using floating-point arithmetic.
    Number operator/(const Number &a) const;
    /// Compute the floating-point remainder.
    Number operator%(const Number &a) const;
    /// Legacy declaration without a definition. Use a mutable number for assignment.
    Number &operator=(const Number &a) const;
    /// Test for greater than.
    Number operator>(const Number &a) const;
    /// Test for less than.
    Number operator<(const Number &a) const;
    /// Compare for equality.
    Number operator==(const Number &a) const;
    /// Test for greater than or equal to.
    Number operator>=(const Number &a) const;
    /// Test for less than or equal to.
    Number operator<=(const Number &a) const;
    /// Test for inequality.
    Number operator!=(const Number &a) const;
    /// Compute logical conjunction as a number.
    Number operator&&(const Number &a) const;
    /// Compute logical disjunction as a number.
    Number operator||(const Number &a) const;
    /// Return numeric one for a false operand and zero otherwise.
    Number operator!() const;
    /// Legacy declaration without a definition. Use a mutable number for assignment.
    Number &operator+=(const Number &a) const;
    /// Legacy declaration without a definition. Use a mutable number for assignment.
    Number &operator-=(const Number &a) const;
    /// Legacy declaration without a definition. Use a mutable number for assignment.
    Number &operator*=(const Number &a) const;
    /// Legacy declaration without a definition. Use a mutable number for assignment.
    Number &operator/=(const Number &a) const;
    /// Legacy declaration without a definition. Use a mutable number for assignment.
    Number &operator%=(const Number &a) const;
};
} // namespace Oblivia

#endif
