// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "../number.h"
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <limits>

namespace Oblivia
{
namespace
{
constexpr auto maxInteger = std::numeric_limits<unsigned long long>::max();
// Comparing with a converted maxInteger can round it up to 2^64.
constexpr long double integerLimit = 0x1p64L;
static_assert(std::numeric_limits<unsigned long long>::digits == 64);
} // namespace

Number::Number()
{
    type = Type::Number;
    calculatable = true;
}

Number::Number(long double n) : Number()
{
    negative = n < 0;
    const auto magnitude = std::abs(n);
    if (std::isnan(n))
        value = NaN{};
    else if (magnitude >= std::numeric_limits<Decimal>::max())
        value = Infinity{};
    else if (magnitude < integerLimit && std::trunc(magnitude) == magnitude)
        value = static_cast<Integer>(magnitude);
    else
        value = magnitude;
}

Number::Number(const std::string &text) : Number()
{
    // Parse integral spellings (including trailing decimal zeros) without
    // rounding.
    const auto begin = text.data() + (text.starts_with('-') || text.starts_with('+'));
    const auto end = text.data() + text.size();
    Integer n;
    auto [ptr, error] = std::from_chars(begin, end, n);
    if (error == std::errc{} &&
        (ptr == end || (*ptr == '.' && text.find_first_not_of('0', ptr - text.data() + 1) == std::string::npos)))
    {
        value = n;
        negative = n && text.starts_with('-');
        return;
    }
    *this = Number(std::strtold(text.c_str(), nullptr));
}

long double Number::decimal() const
{
    Decimal n;
    if (auto i = std::get_if<Integer>(&value))
        n = static_cast<Decimal>(*i);
    else if (auto d = std::get_if<Decimal>(&value))
        n = *d;
    else if (std::holds_alternative<Infinity>(value))
        n = std::numeric_limits<Decimal>::infinity();
    else
        n = std::numeric_limits<Decimal>::quiet_NaN();
    return negative ? -n : n;
}

float Number::getFloatValue() const
{
    const auto n = decimal();
    if (std::abs(n) > std::numeric_limits<float>::max())
        return negative ? -std::numeric_limits<float>::infinity() : std::numeric_limits<float>::infinity();
    return static_cast<float>(n);
}

bool Number::validIndex(size_t exclusiveLimit) const
{
    return !negative && compare(Number(exclusiveLimit)) < 0;
}

size_t Number::getSizeT() const
{
    if (negative)
        return 0;
    if (auto i = std::get_if<Integer>(&value))
        return static_cast<size_t>(*i);
    if (auto d = std::get_if<Decimal>(&value); d && *d < std::ldexp(1.L, std::numeric_limits<size_t>::digits))
        return static_cast<size_t>(*d);
    return 0;
}

void Number::print(std::ostream &os) const
{
    if (auto i = std::get_if<Integer>(&value))
    {
        if (negative)
            os << '-';
        os << *i;
    }
    else
        os << decimal();
}

Number::operator bool() const
{
    return !std::holds_alternative<NaN>(value) && decimal() != 0;
}

Number Number::add(const Number &other, bool subtract) const
{
    auto a = std::get_if<Integer>(&value);
    auto b = std::get_if<Integer>(&other.value);
    if (a && b)
    {
        if (negative != (other.negative != subtract))
        {
            Number result(*a >= *b ? *a - *b : *b - *a);
            result.negative = *a != *b && (negative != (*a < *b));
            return result;
        }
        if (*a <= maxInteger - *b)
        {
            Number result(*a + *b);
            result.negative = negative && (*a || *b);
            return result;
        }
    }
    return Number(subtract ? decimal() - other.decimal() : decimal() + other.decimal());
}

Number Number::operator+(const Number &other) const
{
    return add(other, false);
}
Number Number::operator-(const Number &other) const
{
    return add(other, true);
}

Number Number::operator*(const Number &other) const
{
    auto a = std::get_if<Integer>(&value);
    auto b = std::get_if<Integer>(&other.value);
    if (a && b && (!*b || *a <= maxInteger / *b))
    {
        Number result(*a * *b);
        result.negative = *a && *b && negative != other.negative;
        return result;
    }
    return Number(decimal() * other.decimal());
}

Number Number::operator/(const Number &other) const
{
    auto a = std::get_if<Integer>(&value);
    auto b = std::get_if<Integer>(&other.value);
    if (a && b && *b && *a % *b == 0)
    {
        Number result(*a / *b);
        result.negative = *a && negative != other.negative;
        return result;
    }
    if (b && !*b)
    {
        if (!bool(*this))
            return Number(std::numeric_limits<Decimal>::quiet_NaN());
        auto infinity = std::numeric_limits<Decimal>::infinity();
        return Number(negative ? -infinity : infinity);
    }
    return Number(decimal() / other.decimal());
}

Number Number::operator%(const Number &other) const
{
    auto a = std::get_if<Integer>(&value);
    auto b = std::get_if<Integer>(&other.value);
    if (a && b && *b)
    {
        Number result(*a % *b);
        result.negative = negative && *a % *b != 0;
        return result;
    }
    if ((b && !*b) || std::holds_alternative<Infinity>(value))
        return Number(std::numeric_limits<Decimal>::quiet_NaN());
    if (std::holds_alternative<Infinity>(other.value))
        return *this;
    return Number(std::fmod(decimal(), other.decimal()));
}

std::partial_ordering Number::compare(const Number &other) const
{
    using Order = std::partial_ordering;
    if (std::holds_alternative<NaN>(value) || std::holds_alternative<NaN>(other.value))
        return Order::unordered;
    if (negative != other.negative)
        return negative ? Order::less : Order::greater;
    auto a = std::get_if<Integer>(&value);
    auto b = std::get_if<Integer>(&other.value);
    if (!a && !b)
        return decimal() <=> other.decimal();
    if (!a)
        return 0 <=> other.compare(*this);
    Order order = Order::less;
    if (b)
        order = *a <=> *b;
    // A decimal below the integer limit always has a fractional part.
    else if (auto d = std::get_if<Decimal>(&other.value); d && *d < integerLimit)
        order = *a <= static_cast<Integer>(*d) ? Order::less : Order::greater;
    return negative ? 0 <=> order : order;
}

Number Number::operator!() const
{
    return Number(!bool(*this));
}
Number Number::operator==(const Number &other) const
{
    return Number(compare(other) == 0);
}
Number Number::operator!=(const Number &other) const
{
    return Number(compare(other) != 0);
}
Number Number::operator<(const Number &other) const
{
    return Number(compare(other) < 0);
}
Number Number::operator>(const Number &other) const
{
    return Number(compare(other) > 0);
}
Number Number::operator<=(const Number &other) const
{
    return Number(compare(other) <= 0);
}
Number Number::operator>=(const Number &other) const
{
    return Number(compare(other) >= 0);
}
Number Number::operator&&(const Number &other) const
{
    return Number(bool(*this) && bool(other));
}
Number Number::operator||(const Number &other) const
{
    return Number(bool(*this) || bool(other));
}
} // namespace Oblivia
