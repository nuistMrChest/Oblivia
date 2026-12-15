// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Extensible objects and their named storage locations.
#ifndef OBJECT_H
#define OBJECT_H

#include "function.h"
#include "number.h"
#include "value.h"
#include "variable.h"
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace Oblivia
{
class Object;

/// A named writable slot belonging to an object.
class Attribute : public Calculatable
{
  private:
    const int index;
    const Object *father;

  public:
    /// Current type or dispatch tag.
    Type type;
    /// Binding or field name.
    const std::string name;
    /// Return the stored type tag without following references.
    Type getType() const;
    /// Storage associated with this slot.
    ValueType as{type, calculatable};
    /// Create a default Attribute instance.
    Attribute();
    /// Create a slot at position i in f, initialized to zero.
    Attribute(const std::string &n, const Object &f, int i);
    /// Create a slot at position i in f, copying the supplied value.
    Attribute(const std::string &n, const Object &f, int i, const Number &a);
    /// Create a slot at position i in f, copying the supplied value.
    Attribute(const std::string &n, const Object &f, int i, const std::unique_ptr<Array> &a);
    /// Create a slot at position i in f, copying the supplied value.
    Attribute(const std::string &n, const Object &f, int i, const std::unique_ptr<Object> &a);
    /// Create a slot at position i in f, copying the supplied value.
    Attribute(const std::string &n, const Object &f, int i, const std::unique_ptr<String> &a);
    /// Create a slot at position i in f, copying the supplied value.
    Attribute(const std::string &n, const Object &f, int i, const std::unique_ptr<Reference> &a);
    /// Create a slot at position i in f, copying the supplied value.
    Attribute(const std::string &n, const Object &f, int i, const std::unique_ptr<Function> &a);
    /// Replace the stored value and return this instance.
    Attribute &operator=(const Attribute &a);
    /// Compare for equality.
    Number operator==(const Attribute &a) const;
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    Number &getNumber();
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    const Number &getConstNumber() const;
    /// Write the printable representation to os and return the stream.
    friend std::ostream &operator<<(std::ostream &os, const Attribute &a);
};

/// Ordered attribute storage with an index for name lookup.
class Object : public Value
{
  private:
    std::vector<std::unique_ptr<Attribute>> attributes;

  public:
    /// Map from attribute names to insertion positions.
    std::unordered_map<std::string, int> getIndex;
    /// Create a default Object instance.
    Object();
    /// Copy the object value.
    Object(const Object &a);
    /// Replace the stored value and return this instance.
    Object &operator=(const Object &a);
    /// Return the writable field. The name must already exist in the object.
    Attribute &visitAttribute(const std::string &name);
    /// Append a new field initialized to zero. The name must be unused.
    void addAttribute(const std::string &name);
    /// Append a new field initialized from a copy of the supplied value. The name must be unused.
    void addAttribute(const std::string &name, const Number &a);
    /// Append a new field initialized from a copy of the supplied value. The name must be unused.
    void addAttribute(const std::string &name, const std::unique_ptr<Array> &a);
    /// Append a new field initialized from a copy of the supplied value. The name must be unused.
    void addAttribute(const std::string &name, const std::unique_ptr<Object> &a);
    /// Append a new field initialized from a copy of the supplied value. The name must be unused.
    void addAttribute(const std::string &name, const std::unique_ptr<String> &a);
    /// Append a new field initialized from a copy of the supplied value. The name must be unused.
    void addAttribute(const std::string &name, const std::unique_ptr<Reference> &a);
    /// Append a new field initialized from a copy of the supplied value. The name must be unused.
    void addAttribute(const std::string &name, const std::unique_ptr<Function> &a);
    /// Write the fields in insertion order to os without appending a newline.
    void print(std::ostream &os) const;
    /// Compare field values in insertion order, ignoring names.
    Number operator==(const Object &a) const;
    /// Check for a field without inserting a name into the index.
    bool attributeExist(const std::string &a);
};
} // namespace Oblivia

#endif
