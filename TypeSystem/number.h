// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Numbers and numeric access to runtime values.
#ifndef NUMBER_H
#define NUMBER_H

#include "value.h"
#include <compare>
#include <concepts>
#include <string>
#include <variant>

namespace Oblivia
{
class Number;

/// Numeric access interface for values and slots that can hold numbers.
class Calculatable
{
  public:
    /// Borrow the numeric payload. The caller must ensure the slot supports
    /// numeric access.
    virtual Number &getNumber() = 0;
    /// Borrow the numeric payload. The caller must ensure the slot supports
    /// numeric access.
    virtual const Number &getConstNumber() const = 0;
    /// Whether numeric access is available.
    bool calculatable;
};

/// A signed number with an exact 64-bit integer magnitude, a long double, infinity or NaN.
///
/// Integer arithmetic promotes to long double when the magnitude would overflow
/// or division has a remainder. Floating-point results return to integer storage
/// when integral and in range. The largest long double magnitude is reserved
/// for infinity. Comparisons and logical operations return numeric zero or one.
class Number : public Value, public Calculatable
{
    /// Exact magnitude from zero through 2^64 - 1.
    using Integer = unsigned long long;
    /// Floating-point magnitude with platform-dependent precision.
    using Decimal = long double;
    /// Infinity with its sign stored separately.
    struct Infinity
    {
    };
    /// Unordered result of an invalid operation.
    struct NaN
    {
    };
    /// True for negative finite values and negative infinity.
    bool negative = false;
    /// Unsigned magnitude or special value tag.
    std::variant<Integer, Decimal, Infinity, NaN> value{0ULL};

    /// Convert to a signed long double, potentially rounding large integers.
    Decimal decimal() const;
    /// Combine signed magnitudes, reversing the second sign when subtract is true.
    Number add(const Number &other, bool subtract) const;
    /// Compare signed values exactly across storage types. NaN is unordered.
    std::partial_ordering compare(const Number &other) const;

  public:
    /// Initialize to zero.
    Number();
    /// Store the sign and magnitude of an integer up to 64 bits wide.
    template <std::integral T> Number(T n) : Number()
    {
        negative = n < 0;
        // Unsigned subtraction also handles the most negative signed integer.
        value = negative ? 0ULL - static_cast<Integer>(n) : static_cast<Integer>(n);
    }
    /// Normalize a floating-point value, including infinities and NaN.
    Number(long double n);
    /// Parse a validated decimal literal, preserving exact in-range integers.
    Number(const std::string &text);
    /// Convert to float with possible precision loss. Out-of-range magnitudes yield signed infinity.
    float getFloatValue() const;
    /// Check that the value is finite, nonnegative and below exclusiveLimit before truncation.
    bool validIndex(size_t exclusiveLimit) const;
    /// Truncate toward zero. Call validIndex() first to check the range.
    size_t getSizeT() const;
    /// Write the signed value without a newline, preserving all integer digits.
    void print(std::ostream &os) const override;
    /// Borrow this numeric value.
    Number &getNumber() override { return *this; }
    /// Borrow this numeric value for reading.
    const Number &getConstNumber() const override { return *this; }
    /// Return false for zero and NaN, true otherwise.
    operator bool() const;
    /// Return one for zero or NaN and zero otherwise.
    Number operator!() const;
    /// Add the operands, promoting before integer overflow.
    Number operator+(const Number &other) const;
    /// Subtract the right operand, promoting before integer overflow.
    Number operator-(const Number &other) const;
    /// Multiply the operands, promoting before integer overflow.
    Number operator*(const Number &other) const;
    /// Keep exact integer quotients. Division by zero yields signed infinity or NaN for zero over zero.
    Number operator/(const Number &other) const;
    /// Return the remainder with the dividend sign. A zero divisor or infinite dividend yields NaN.
    Number operator%(const Number &other) const;
    /// Test equality. NaN is unequal to every value, including itself.
    Number operator==(const Number &other) const;
    /// Test inequality. Any NaN operand makes the result true.
    Number operator!=(const Number &other) const;
    /// Test for less than. NaN makes the result false.
    Number operator<(const Number &other) const;
    /// Test for greater than. NaN makes the result false.
    Number operator>(const Number &other) const;
    /// Test for less than or equal to. NaN makes the result false.
    Number operator<=(const Number &other) const;
    /// Test for greater than or equal to. NaN makes the result false.
    Number operator>=(const Number &other) const;
    /// Return one if both operands are true and zero otherwise.
    Number operator&&(const Number &other) const;
    /// Return one if either operand is true and zero otherwise.
    Number operator||(const Number &other) const;
    /// Store the sum and return this number by reference.
    Number &operator+=(const Number &other) { return *this = *this + other; }
    /// Store the difference and return this number by reference.
    Number &operator-=(const Number &other) { return *this = *this - other; }
    /// Store the product and return this number by reference.
    Number &operator*=(const Number &other) { return *this = *this * other; }
    /// Store the quotient and return this number by reference.
    Number &operator/=(const Number &other) { return *this = *this / other; }
    /// Store the remainder and return this number by reference.
    Number &operator%=(const Number &other) { return *this = *this % other; }
};
} // namespace Oblivia
#endif
