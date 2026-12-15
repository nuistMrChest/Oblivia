// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Runtime storage, scoped name lookup and frame cleanup.
#ifndef VARIABLE_H
#define VARIABLE_H

#include "number.h"
#include "value.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace Oblivia
{
class Array;
class Object;
class String;
class Reference;
class Function;

/// Variant storage with reverse references. Copies preserve reference targets and clone functions.
struct ValueType
{
    std::variant<Number, std::unique_ptr<Array>, std::unique_ptr<Object>, std::unique_ptr<String>,
                 std::unique_ptr<Reference>, std::shared_ptr<Function>, std::monostate>
        v; ///< Active variant payload.
    /// Live references pointing directly at this storage.
    std::vector<Reference *> refed_by;

    /// Access the number payload of the matching variant.
    Number &Num();
    /// Access the array payload of the matching variant.
    Array &Arr();
    /// Access the object payload of the matching variant.
    Object &Obj();
    /// Access the string payload of the matching variant.
    String &Str();
    /// Access the reference payload of the matching variant.
    Reference &Ref();
    /// Access the function payload of a function slot.
    Function &Fun();

    /// Access the number payload of the matching variant.
    const Number &Num() const;
    /// Access the array payload of the matching variant.
    const Array &Arr() const;
    /// Access the object payload of the matching variant.
    const Object &Obj() const;
    /// Access the string payload of the matching variant.
    const String &Str() const;
    /// Access the reference payload of the matching variant.
    const Reference &Ref() const;
    /// Access the function payload of a function slot.
    const Function &Fun() const;

    /// Borrowed tag of the enclosing slot, or nullptr for detached values.
    Type *holderType = nullptr;
    /// Borrowed numeric flag of the enclosing slot.
    bool *holderCal = nullptr;
    /// Attach storage to a type tag and numeric flag that outlive this slot.
    ValueType(Type &t, bool &cal);
    /// After replacing v, refresh the holder tag, numeric flag and reference backlink.
    void sync();
    /// Create detached storage containing numeric zero.
    ValueType();
    /// Copy the payload without inheriting the source slot or its borrowers.
    ValueType(const ValueType &a);
    /// Copy a payload while retaining this location and its borrowers.
    ValueType &operator=(const ValueType &a);
    /// Invalidate direct borrowers and convert their live holders to null.
    ~ValueType();
};

/// Check storage identity recursively through owned array and object slots, without following borrows.
bool contains(ValueType &root, ValueType *target);
/// Borrow a number or direct numeric referent. Check the type first to avoid fallback storage.
Number &getNumberRef(ValueType &a, Type t);
/// Copy a number or direct numeric referent, falling back to zero.
Number getNumber(const ValueType &a, Type t);

/// Test for an array or a direct reference to an array.
bool isArray(const ValueType &a, Type t);
/// Borrow an array or direct array referent. Check isArray first.
Array &getArrayRef(ValueType &a, Type t);
/// Copy an array or direct array referent, falling back to an empty array.
Array getArray(const ValueType &a, Type t);

/// Identity of a binding within a single dynamic scope.
struct VarKey
{
    /// Binding or field name.
    std::string name;
    /// Dynamic scope level.
    size_t level;
    /// Compare for equality.
    bool operator==(const VarKey &a) const;
    /// Pair name n with dynamic level l.
    VarKey(const std::string &n, size_t l);
};

/// Hash combining the binding name and scope level.
struct VarKeyHash
{
    /// Combine the hashes of a binding name and level.
    size_t operator()(const VarKey &a) const noexcept;
};

/// A typed storage slot. Named instances register themselves and must be heap allocated for clearScope().
class Variable : public Calculatable
{
  private:
    std::string name;
    size_t scope_level;

  public:
    /// Current type or dispatch tag.
    Type type;
    /// Storage associated with this slot.
    ValueType as{type, calculatable};
    /// Registered heap bindings released by clearScope().
    static std::unordered_map<VarKey, Variable *, VarKeyHash> variables;
    /// Create an unregistered temporary initialized to zero.
    Variable() : scope_level(0), type(Type::Number)
    {
        calculatable = true;
    }
    /// Search from level toward the outermost scope. Return nullptr if the name is absent.
    static Variable *find(const std::string &name, size_t level);
    /// Delete registered bindings at level and deeper, invalidating references to them.
    static void clearScope(size_t level);
    /// Stack of active function parameter levels.
    static std::vector<size_t> frames;
    /// Register a zero-initialized binding. The name must be unused at level l.
    Variable(size_t l, const std::string &n);
    /// Register the supplied number under name n at level l.
    Variable(size_t l, const std::string &n, const Number &v);
    /// Register an independent array copy under name n at level l.
    Variable(size_t l, const std::string &n, const Array &v);
    /// Register a copy of the object and its attributes under name n at level l.
    Variable(size_t l, const std::string &n, const Object &v);
    /// Register a copy of the supplied string under name n at level l.
    Variable(size_t l, const std::string &n, const String &v);
    /// Register a new borrow of the same target under name n at level l.
    Variable(size_t l, const std::string &n, const Reference &v);
    /// Register a polymorphic clone of the callable under name n at level l.
    Variable(size_t l, const std::string &n, const Function &v);
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    Number &getNumber();
    /// Borrow the numeric payload. The caller must ensure the slot supports numeric access.
    const Number &getConstNumber() const;
    /// Return the stored type tag without following references.
    Type getType() const;
};
/// RAII cleanup for a scope and its descendants. Level zero disables cleanup.
struct ScopeGuard
{
    /// Dynamic scope level.
    size_t level;
    /// Arrange cleanup of level l and all deeper levels.
    explicit ScopeGuard(size_t l) : level(l)
    {
    }
    /// Release the guarded scope unless cleanup was disabled.
    ~ScopeGuard()
    {
        if (level)
            Variable::clearScope(level);
    }
};
} // namespace Oblivia

#endif
