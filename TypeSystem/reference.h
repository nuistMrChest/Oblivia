// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Borrowed storage and reverse registration for lifetime tracking.
#ifndef REFERENCE_H
#define REFERENCE_H

#include "number.h"
#include "value.h"
#include <iostream>

namespace Oblivia
{
struct ValueType;
class Number;
/// Non-owning link registered with a target until destruction or rebinding.
class Reference : public Value, public Calculatable
{
  public:
    /// Slot storing this reference, if attached.
    ValueType *holder = nullptr;
    /// Directly borrowed storage, cleared on expiration.
    ValueType *ref;
    /// Borrowed tag of the direct target.
    Type *ref_type;
    /// Whether the direct target is still alive.
    bool refed;

    /// Write the borrowed value with cycle detection to os without appending a newline.
    void print(std::ostream &os) const;
    /// Create a default Reference instance.
    Reference();
    /// Register with v and borrow its tag t. Both must belong to the same live slot.
    Reference(ValueType &v, Type *t);
    /// Register a second link to the same target.
    Reference(const Reference &a);
    /// Unregister the old target and register with the new one.
    Reference &operator=(const Reference &a);
    /// Check whether both links point to the same live target.
    Number operator==(const Reference &a) const;
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    Number &getNumber();
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    const Number &getConstNumber() const;
    /// Remove this registration if its target still exists.
    ~Reference();
};
} // namespace Oblivia

#endif
