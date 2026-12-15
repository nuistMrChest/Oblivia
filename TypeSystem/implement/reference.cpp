// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "../reference.h"
#include "../array.h"
#include "../number.h"
#include "../object.h"
#include "../string.h"
#include "../variable.h"
#include <algorithm>
#include <iostream>
#include <unordered_set>

namespace Oblivia
{
void Reference::print(std::ostream &os) const
{
    static thread_local std::unordered_set<const ValueType *> printing;
    if (refed)
    {
        if (!printing.insert(ref).second)
        {
            os << "<cyclic reference>";
            return;
        }
        switch (*ref_type)
        {
        case Type::Null:
            os << "null";
            break;
        case Type::Reference:
            os << ref->Ref();
            break;
        case Type::Number:
            os << ref->Num();
            break;
        case Type::Array:
            os << ref->Arr();
            break;
        case Type::Object:
            os << ref->Obj();
            break;
        case Type::String:
            os << ref->Str();
            break;
        default:
            os << "";
        }
        printing.erase(ref);
    }
    else
    {
        os << "null";
    }
}

Reference::Reference()
{
    ref = nullptr;
    ref_type = nullptr;
    refed = false;
    type = Type::Reference;
    calculatable = false;
}

Reference::Reference(ValueType &v, Type *t)
{
    ref = &v;
    ref_type = t;
    refed = true;
    type = Type::Reference;
    v.refed_by.push_back(this);
    if (*t == Type::Number)
        calculatable = true;
    else
        calculatable = false;
}

Reference::Reference(const Reference &a)
{
    this->ref = a.ref;
    this->type = a.type;
    this->refed = a.refed;
    this->ref_type = a.ref_type;
    if (ref)
        ref->refed_by.push_back(this);
    this->calculatable = a.calculatable;
}

Reference &Reference::operator=(const Reference &a)
{
    if (this == &a)
        return *this;
    if (ref)
        std::erase(ref->refed_by, this);
    calculatable = a.calculatable;
    this->ref = a.ref;
    this->type = a.type;
    this->refed = a.refed;
    this->ref_type = a.ref_type;
    if (ref)
        ref->refed_by.push_back(this);
    return *this;
}

Number Reference::operator==(const Reference &a) const
{
    if (this->refed && this->ref == a.ref)
        return Number(1);
    return Number(0);
}

Number &Reference::getNumber()
{
    return ref->Num();
}

const Number &Reference::getConstNumber() const
{
    return ref->Num();
}

Reference::~Reference()
{
    if (ref != nullptr)
    {
        ref->refed_by.erase(std::remove(ref->refed_by.begin(), ref->refed_by.end(), this), ref->refed_by.end());
    }
}
} // namespace Oblivia
