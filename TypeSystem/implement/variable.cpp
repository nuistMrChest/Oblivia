// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "../variable.h"
#include "../../Statement/statement.h"
#include "../array.h"
#include "../function.h"
#include "../number.h"
#include "../object.h"
#include "../reference.h"
#include "../string.h"
#include "../value.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <variant>

namespace Oblivia
{
std::unordered_map<VarKey, Variable *, VarKeyHash> Variable::variables;

Number &ValueType::Num()
{
    return std::get<Number>(v);
}

Array &ValueType::Arr()
{
    return *std::get<std::unique_ptr<Array>>(v);
}

Object &ValueType::Obj()
{
    return *std::get<std::unique_ptr<Object>>(v);
}

String &ValueType::Str()
{
    return *std::get<std::unique_ptr<String>>(v);
}

Reference &ValueType::Ref()
{
    return *std::get<std::unique_ptr<Reference>>(v);
}

Function &ValueType::Fun()
{
    return *std::get<std::shared_ptr<Function>>(v);
}

const Number &ValueType::Num() const
{
    return std::get<Number>(v);
}

const Array &ValueType::Arr() const
{
    return *std::get<std::unique_ptr<Array>>(v);
}

const Object &ValueType::Obj() const
{
    return *std::get<std::unique_ptr<Object>>(v);
}

const String &ValueType::Str() const
{
    return *std::get<std::unique_ptr<String>>(v);
}

const Reference &ValueType::Ref() const
{
    return *std::get<std::unique_ptr<Reference>>(v);
}

const Function &ValueType::Fun() const
{
    return *std::get<std::shared_ptr<Function>>(v);
}

ValueType::ValueType()
{
    this->v = Number(0);
}

ValueType::ValueType(Type &t, bool &cal) : holderType(&t), holderCal(&cal)
{
}

ValueType::ValueType(const ValueType &a)
{
    *this = a;
}

void ValueType::sync()
{
    if (std::holds_alternative<std::unique_ptr<Reference>>(v) && !Ref().refed)
        v = std::monostate{};
    if (holderType)
    {
        static constexpr Type types[] = {Type::Number,    Type::Array,    Type::Object, Type::String,
                                         Type::Reference, Type::Function, Type::Null};
        static_assert(std::size(types) == std::variant_size_v<decltype(v)>);
        *holderType = types[v.index()];
        *holderCal = *holderType == Type::Number || (*holderType == Type::Reference && Ref().calculatable);
    }
    if (std::holds_alternative<std::unique_ptr<Reference>>(v))
        Ref().holder = this;
}

ValueType &ValueType::operator=(const ValueType &a)
{
    if (std::holds_alternative<Number>(a.v))
        this->v = a.Num();
    else if (std::holds_alternative<std::unique_ptr<Array>>(a.v))
        this->v = std::make_unique<Array>(a.Arr());
    else if (std::holds_alternative<std::unique_ptr<Object>>(a.v))
        this->v = std::make_unique<Object>(a.Obj());
    else if (std::holds_alternative<std::unique_ptr<String>>(a.v))
        this->v = std::make_unique<String>(a.Str());
    else if (std::holds_alternative<std::unique_ptr<Reference>>(a.v))
        this->v = std::make_unique<Reference>(a.Ref());
    else if (std::holds_alternative<std::shared_ptr<Function>>(a.v))
        this->v = a.Fun().clone();
    else
        this->v = std::monostate{};
    sync();
    return *this;
}

ValueType::~ValueType()
{
    auto refs = std::move(refed_by);
    for (auto r : refs)
    {
        r->ref = nullptr;
        r->ref_type = nullptr;
        r->refed = false;
        if (auto h = r->holder)
        {
            h->v = std::monostate{};
            h->sync();
        }
    }
}

bool contains(ValueType &root, ValueType *target)
{
    if (&root == target)
        return true;
    if (*root.holderType == Type::Array)
    {
        auto &array = root.Arr();
        for (int i = 0; i < array.getLength(); ++i)
            if (contains(array.visitValue(i).as, target))
                return true;
    }
    else if (*root.holderType == Type::Object)
    {
        auto &obj = root.Obj();
        for (auto &[name, index] : obj.getIndex)
            if (contains(obj.visitAttribute(name).as, target))
                return true;
    }
    return false;
}

std::vector<size_t> Variable::frames;
Variable *Variable::find(const std::string &name, size_t level)
{
    for (; level > 0; --level)
    {
        auto i = variables.find({name, level});
        if (i != variables.end() && i->second)
            return i->second;
    }
    return nullptr;
}

void Variable::clearScope(size_t level)
{
    for (auto i = variables.begin(); i != variables.end();)
    {
        if (i->first.level >= level)
        {
            delete i->second;
            i = variables.erase(i);
        }
        else
            ++i;
    }
}

bool VarKey::operator==(const VarKey &a) const
{
    return this->name == a.name && this->level == a.level;
}

VarKey::VarKey(const std::string &n, size_t l)
{
    this->name = n;
    this->level = l;
}

size_t VarKeyHash::operator()(const VarKey &a) const noexcept
{
    return std::hash<std::string>()(a.name) ^ (std::hash<size_t>()(a.level) << 1);
}

Variable::Variable(size_t l, const std::string &n) : name(n), scope_level(l)
{
    type = Type::Number;
    as.v = Number(0);
    calculatable = true;
    variables[VarKey(n, l)] = this;
}

Variable::Variable(size_t l, const std::string &n, const Number &v) : name(n), scope_level(l)
{
    as.v = v;
    type = Type::Number;
    calculatable = true;
    variables[VarKey(n, l)] = this;
}

Variable::Variable(size_t l, const std::string &n, const Array &v) : name(n), scope_level(l)
{
    as.v = std::make_unique<Array>(v);
    type = Type::Array;
    calculatable = false;
    variables[VarKey(n, l)] = this;
}

Variable::Variable(size_t l, const std::string &n, const Object &v) : name(n), scope_level(l)
{
    as.v = std::make_unique<Object>(v);
    type = Type::Object;
    calculatable = false;
    variables[VarKey(n, l)] = this;
}

Variable::Variable(size_t l, const std::string &n, const String &v) : name(n), scope_level(l)
{
    as.v = std::make_unique<String>(v);
    type = Type::String;
    calculatable = false;
    variables[VarKey(n, l)] = this;
}

Variable::Variable(size_t l, const std::string &n, const Reference &v) : name(n), scope_level(l)
{
    as.v = std::make_unique<Reference>(v);
    as.sync();
    type = Type::Reference;
    calculatable = v.calculatable;
    variables[VarKey(n, l)] = this;
}

Variable::Variable(size_t l, const std::string &n, const Function &v) : name(n), scope_level(l)
{
    as.v = v.clone();
    type = Type::Function;
    calculatable = false;
    variables[VarKey(n, l)] = this;
}

Number &Variable::getNumber()
{
    if (type == Type::Reference)
        return as.Ref().ref->Num();
    return as.Num();
}

const Number &Variable::getConstNumber() const
{
    if (type == Type::Reference)
        return as.Ref().ref->Num();
    return as.Num();
}

Type Variable::getType() const
{
    return type;
}

Number z(0);

Number &getNumberRef(ValueType &a, Type t)
{
    switch (t)
    {
    case Type::Number:
        return a.Num();
    case Type::Reference:
        return a.Ref().ref->Num();
    default:
        return z;
    }
    return z;
}

Number getNumber(const ValueType &a, Type t)
{
    switch (t)
    {
    case Type::Number:
        return a.Num();
    case Type::Reference:
        return a.Ref().ref->Num();
    default:
        return Number(0);
    }
    return Number(0);
}

bool isArray(const ValueType &a, Type t)
{
    switch (t)
    {
    case Type::Array:
        return true;
    case Type::Reference:
        return *(a.Ref().ref_type) == Type::Array;
    default:
        return false;
    }
    return false;
}

Array dfa;

Array &getArrayRef(ValueType &a, Type t)
{
    switch (t)
    {
    case Type::Array:
        return a.Arr();
    case Type::Reference:
        return a.Ref().ref->Arr();
    default:
        return dfa;
    }
    return dfa;
}

Array getArray(const ValueType &a, Type t)
{
    switch (t)
    {
    case Type::Array:
        return a.Arr();
    case Type::Reference:
        return a.Ref().ref->Arr();
    default:
        return dfa;
    }
    return dfa;
}
} // namespace Oblivia
