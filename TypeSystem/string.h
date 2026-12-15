// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Byte strings and their value operations.
#ifndef STRING_H
#define STRING_H

#include "number.h"
#include "value.h"
#include <iostream>
#include <string>

namespace Oblivia
{
/// Owned string with byte-based indexing.
class String : public Value
{
  private:
    std::string content;

  public:
    /// Create a default String instance.
    String();
    /// Copy the supplied bytes without escape processing.
    String(const std::string &s);
    /// Copy the string value.
    String(const String &a);
    /// Borrow the stored bytes for the lifetime of this string.
    const std::string &getCont() const;
    /// Write the value to os without appending a newline.
    void print(std::ostream &os) const;
    /// Return a new string containing both byte sequences.
    String operator+(const String &a) const;
    /// Compare for equality.
    Number operator==(const String &a) const;
    /// Read one byte as a new string. The index must be in range.
    String visitValue(size_t index);
    /// Replace the stored value and return this instance.
    String &operator=(const String &a);
};
} // namespace Oblivia

#endif
