// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "../expression.h"
#include "../../Statement/statement.h"
#include "../../Tokenize/tokenize.h"
#include "../../TypeSystem/type_system.h"
#include <cmath>
#include <limits>
#include <stack>
#include <unordered_set>

#include <iostream>

namespace Oblivia
{
bool isValue(const Token &a)
{
    switch (a.type)
    {
    case TokenType::Number:
    case TokenType::String:
    case TokenType::NullLiteral:
    case TokenType::Identifier:
    case TokenType::FunctionCall:
    case TokenType::Variable:
    case TokenType::ArrayElement:
    case TokenType::ObjectAttribute:
    case TokenType::Object:
    case TokenType::Array:
    case TokenType::Value:
        return true;
    default:
        return false;
    }
}

bool isExpression(const Tokens &a)
{
    bool operand = true;
    int depth = 0;
    for (const auto &t : a)
    {
        if (isValue(t))
        {
            if (!operand)
                return false;
            operand = false;
        }
        else if (t.type == TokenType::Paren && t.str == "(")
        {
            if (!operand)
                return false;
            ++depth;
        }
        else if (t.type == TokenType::Paren && t.str == ")")
        {
            if (operand || --depth < 0)
                return false;
        }
        else if (t.type == TokenType::Operator)
        {
            if (operand != (getArity(t.as.ope()) == 1))
                return false;
            operand = true;
        }
        else
            return false;
    }
    return !operand && depth == 0;
}

Expression::Expression(const Tokens &a, size_t l) : t(a), need_calculatable(false), scope_level(l)
{
}

Expression::Expression() : t(Tokens()), need_calculatable(false), scope_level(0)
{
}

Expression::Expression(const Expression &a)
{
    this->v = a.v;
    this->t = a.t;
    this->need_calculatable = a.need_calculatable;
    this->scope_level = a.scope_level;
}

const Expression &Expression::operator=(const Expression &a)
{
    this->v = a.v;
    this->t = a.t;
    this->need_calculatable = a.need_calculatable;
    this->scope_level = a.scope_level;
    return *this;
}

static ValueType *location(const Token &a, size_t level)
{
    if (a.slot)
        return a.slot->ref;
    switch (a.type)
    {
    case TokenType::Identifier:
        if (auto v = Variable::find(a.str, level))
            return &v->as;
        return nullptr;
    case TokenType::Variable:
        return &std::get<Variable *>(a.as.v)->as;
    case TokenType::ArrayElement:
        return &std::get<ArrayElement *>(a.as.v)->as;
    case TokenType::ObjectAttribute:
        return &std::get<Attribute *>(a.as.v)->as;
    case TokenType::Value:
        return &a.storage->as;
    default:
        return nullptr;
    }
}

ValueType *resolve(ValueType *v)
{
    std::unordered_set<ValueType *> seen;
    while (v && *v->holderType == Type::Reference)
    {
        if (!seen.insert(v).second)
            return nullptr;
        v = v->Ref().ref;
    }
    return v;
}

ValueType &getValueTypeRef(Token &a, size_t level)
{
    return *location(a, level);
}

Type &getTypeRef(Token &a, size_t level)
{
    return *location(a, level)->holderType;
}

ValueType &getTrueValueTypeRef(Token &a, size_t level)
{
    return *resolve(location(a, level));
}

Type &getTrueTypeRef(Token &a, size_t level)
{
    return *getTrueValueTypeRef(a, level).holderType;
}

Type getType(const Token &a, size_t level)
{
    if (auto v = location(a, level))
        return *v->holderType;
    switch (a.type)
    {
    case TokenType::Number:
        return Type::Number;
    case TokenType::String:
        return Type::String;
    case TokenType::Array:
        return Type::Array;
    case TokenType::Object:
        return Type::Object;
    default:
        return Type::Null;
    }
}

Type getTrueType(const Token &a, size_t level)
{
    if (auto v = resolve(location(a, level)))
        return *v->holderType;
    return getType(a, level);
}

ValueType getValueType(const Token &a, size_t level)
{
    if (auto v = location(a, level))
        return *v;
    ValueType v;
    switch (a.type)
    {
    case TokenType::Number:
        v.v = a.as.num();
        break;
    case TokenType::String:
        v.v = std::make_unique<String>(a.as.str());
        break;
    case TokenType::Array:
        v.v = std::make_unique<Array>(a.as.arr());
        break;
    case TokenType::Object:
        v.v = std::make_unique<Object>(a.as.obj());
        break;
    default:
        v.v = std::monostate{};
    }
    return v;
}

ValueType getTrueValueType(const Token &a, size_t level)
{
    if (auto v = resolve(location(a, level)))
        return *v;
    return getValueType(a, level);
}

Token snapshot(const Token &a, size_t level)
{
    Token result(a.line);
    result.type = TokenType::Value;
    result.storage = std::make_shared<Variable>();
    result.storage->as = getValueType(a, level);
    return result;
}

static Number toNumber(const Token &a, size_t level)
{
    return getTrueValueType(a, level).Num();
}

static bool getCal(const Token &a, size_t level)
{
    return getTrueType(a, level) == Type::Number;
}

static bool isString(const Token &a, size_t level)
{
    return getTrueType(a, level) == Type::String;
}

String getString(const Token &a, size_t level)
{
    return getTrueValueType(a, level).Str();
}

Number compair(const Token &left, const Token &right, size_t level)
{
    Type leftT = getTrueType(left, level);
    Type rightT = getTrueType(right, level);
    if (leftT != rightT)
        return Number(0);
    ValueType leftV = getTrueValueType(left, level);
    ValueType rightV = getTrueValueType(right, level);
    switch (leftT)
    {
    case Type::Null:
        return Number(1);
    case Type::Function:
        return Number(leftV.Fun().equals(rightV.Fun()));
    case Type::Number:
        return leftV.Num() == rightV.Num();
    case Type::Array:
        return leftV.Arr() == rightV.Arr();
    case Type::Object:
        return leftV.Obj() == rightV.Obj();
    case Type::String:
        return leftV.Str() == rightV.Str();
    case Type::Reference:
        return leftV.Ref() == rightV.Ref();
    default:
        return Number(0);
    }
    return Number(0);
}

Situation operate(Token &res, Operator ope, Token &left, Token &right, size_t level)
{
    if ((left.slot && !left.slot->refed) || (right.slot && !right.slot->refed))
        return Situation::NotValue;
    if (left.type == TokenType::Identifier && !location(left, level))
        return Situation::VariableNotFound;
    bool attribute =
        ope == Operator::AttributeDereferencing ||
        ((ope == Operator::Addition || ope == Operator::AdditionAssignment) && getType(left, level) == Type::Object);
    if (!attribute && right.type == TokenType::Identifier && !location(right, level))
        return Situation::VariableNotFound;
    bool leftCal = getCal(left, level);
    bool rightCal = getCal(right, level);
    switch (ope)
    {
    case Operator::Addition: {
        if (getType(left, level) == Type::Object)
        {
            if (right.type != TokenType::Identifier)
                return Situation::BadAttributeName;
            res.str = "$";
            res.type = TokenType::Object;
            res.as.v = Object(getValueType(left, level).Obj());
            res.as.obj().addAttribute(right.str);
        }
        else
        {
            if ((leftCal && rightCal))
            {
                res.str = "$";
                res.type = TokenType::Number;
                res.as.num() = toNumber(left, level) + toNumber(right, level);
            }
            else if (isString(left, level) && isString(right, level))
            {
                res.str = "$";
                res.type = TokenType::String;
                res.as.v = getString(left, level) + getString(right, level);
            }
            else
                return Situation::NotCalcutalable;
        }
        break;
    }
    case Operator::Subtraction: {
        if (!(leftCal && rightCal))
            return Situation::NotCalcutalable;
        res.str = "$";
        res.type = TokenType::Number;
        res.as.num() = toNumber(left, level) - toNumber(right, level);
        break;
    }
    case Operator::Multiplication: {
        if (!(leftCal && rightCal))
            return Situation::NotCalcutalable;
        res.str = "$";
        res.type = TokenType::Number;
        res.as.num() = toNumber(left, level) * toNumber(right, level);
        break;
    }
    case Operator::Division: {
        if (!(leftCal && rightCal))
            return Situation::NotCalcutalable;
        res.str = "$";
        res.type = TokenType::Number;
        res.as.num() = toNumber(left, level) / toNumber(right, level);
        break;
    }
    case Operator::Modulo: {
        if (!(leftCal && rightCal))
            return Situation::NotCalcutalable;
        res.str = "$";
        res.type = TokenType::Number;
        res.as.num() = toNumber(left, level) % toNumber(right, level);
        break;
    }
    case Operator::And: {
        if (!(leftCal && rightCal))
            return Situation::NotCalcutalable;
        res.str = "$";
        res.type = TokenType::Number;
        res.as.num() = toNumber(left, level) && toNumber(right, level);
        break;
    }
    case Operator::Or: {
        if (!(leftCal && rightCal))
            return Situation::NotCalcutalable;
        res.str = "$";
        res.type = TokenType::Number;
        res.as.num() = toNumber(left, level) || toNumber(right, level);
        break;
    }
    case Operator::Equality: {
        res.str = "$";
        res.type = TokenType::Number;
        res.as.num() = compair(left, right, level);
        break;
    }
    case Operator::Inequality: {
        res.str = "$";
        res.type = TokenType::Number;
        res.as.num() = (!compair(left, right, level));
        break;
    }
    case Operator::GreaterThan: {
        if (!(leftCal && rightCal))
            return Situation::NotCalcutalable;
        res.str = "$";
        res.type = TokenType::Number;
        res.as.v = toNumber(left, level) > toNumber(right, level);
        break;
    }
    case Operator::LessThan: {
        if (!(leftCal && rightCal))
            return Situation::NotCalcutalable;
        res.str = "$";
        res.type = TokenType::Number;
        res.as.num() = toNumber(left, level) < toNumber(right, level);
        break;
    }
    case Operator::GreaterThanOrEqualTo: {
        if (!(leftCal && rightCal))
            return Situation::NotCalcutalable;
        res.str = "$";
        res.type = TokenType::Number;
        res.as.num() = toNumber(left, level) >= toNumber(right, level);
        break;
    }
    case Operator::LessThanOrEqualTo: {
        if (!(leftCal && rightCal))
            return Situation::NotCalcutalable;
        res.str = "$";
        res.type = TokenType::Number;
        res.as.num() = toNumber(left, level) <= toNumber(right, level);
        break;
    }
    case Operator::Assignment: {
        if (!isOwner(left, level))
            return Situation::NotAssignable;
        if (getType(right, level) == Type::Function)
            return Situation::NotAssigner;
        getValueTypeRef(left, level) = getValueType(right, level);
        res = left;
        break;
    }
    case Operator::AdditionAssignment:
    case Operator::SubtractionAssignment:
    case Operator::MultiplicationAssignment:
    case Operator::DivisionAssignment:
    case Operator::ModuloAssignment: {
        if (!isOwner(left, level))
            return Situation::NotAssignable;
        if (attribute)
        {
            if (right.type != TokenType::Identifier)
                return Situation::BadAttributeName;
            auto &obj = getValueTypeRef(left, level).Obj();
            if (obj.attributeExist(right.str))
                return Situation::AttributeExist;
            obj.addAttribute(right.str);
        }
        else
        {
            static constexpr Operator ops[] = {Operator::Addition, Operator::Subtraction, Operator::Multiplication,
                                               Operator::Division, Operator::Modulo};
            Token value;
            auto status = operate(value, ops[int(ope) - int(Operator::AdditionAssignment)], left, right, level);
            if (status != Situation::Success)
                return status;
            getTrueValueTypeRef(left, level) = getValueType(value, level);
        }
        res = left;
        break;
    }
    case Operator::ElementIndexing: {
        if (!rightCal)
            return Situation::BadIndexing;
        auto number = toNumber(right, level);
        float raw = number.getFloatValue();
        if (!std::isfinite(raw) || raw < 0 || raw >= static_cast<float>(std::numeric_limits<size_t>::max()))
            return Situation::BadIndexing;
        size_t index = number.getSizeT();
        if (isString(left, level))
        {
            auto str = getString(left, level);
            if (index >= str.getCont().size())
                return Situation::BadIndexing;
            res.type = TokenType::String;
            res.as.v = str.visitValue(index);
            break;
        }
        if (getTrueType(left, level) != Type::Array)
            return Situation::NotArray;
        auto &arr = getTrueValueTypeRef(left, level).Arr();
        if (index >= arr.getLength())
            return Situation::BadIndexing;
        res.type = TokenType::ArrayElement;
        res.as.v = &arr.visitValue(index);
        res.storage = left.storage;
        auto slot = location(res, level);
        res.slot = std::make_shared<Reference>(*slot, slot->holderType);
        break;
    }
    case Operator::AttributeDereferencing: {
        if (right.type != TokenType::Identifier)
            return Situation::BadAttribute;
        if (getTrueType(left, level) != Type::Object)
            return Situation::NotObject;
        std::string tmpAt = right.str;
        if (!location(left, level))
            left = snapshot(left, level);
        Object &tmpO = getTrueValueTypeRef(left, level).Obj();
        res.str = "$";
        res.type = TokenType::ObjectAttribute;
        if (!tmpO.attributeExist(tmpAt))
            return Situation::BadIndexing;
        res.as.v = &tmpO.visitAttribute(tmpAt);
        res.storage = left.storage;
        auto slot = location(res, level);
        res.slot = std::make_shared<Reference>(*slot, slot->holderType);
        break;
    }
    default:
        return Situation::BadBinaryOperator;
    }
    return Situation::Success;
}

Situation operate(Token &res, Operator ope, Token &right, size_t level)
{
    if (right.slot && !right.slot->refed)
        return Situation::NotValue;
    if (ope != Operator::Not)
        return Situation::BadUnaryOperator;
    if (!getCal(right, level))
        return Situation::NotCalcutalable;
    res.type = TokenType::Number;
    res.as.v = !toNumber(right, level);
    return Situation::Success;
}

Situation Expression::calculate()
{
    Tokens rev;
    std::stack<Token> stk;
    for (int i = 0; i < t.size(); i++)
    {
        if (t[i].type == TokenType::FunctionCall)
        {
            Token value;
            auto status = t[i].as.fc().call(value, scope_level);
            if (status != Situation::Success)
                return status;
            rev.push_back(value);
            continue;
        }
        if (isValue(t[i]))
        {
            rev.push_back(t[i]);
            continue;
        }
        if (t[i].str == "(")
            stk.push(t[i]);
        if (t[i].str == ")")
        {
            while (!stk.empty() && stk.top().str != "(")
            {
                rev.push_back(stk.top());
                stk.pop();
            }
            if (stk.empty())
                return Situation::FailedReverse;
            stk.pop();
        }
        if (t[i].type == TokenType::Operator)
        {
            if (getAssociativity(t[i].as.ope()) == Associativity::Left)
                while (!stk.empty() && stk.top().type == TokenType::Operator &&
                       getPrecedence(stk.top().as.ope()) >= getPrecedence(t[i].as.ope()))
                {
                    rev.push_back(stk.top());
                    stk.pop();
                }
            else if (getAssociativity(t[i].as.ope()) == Associativity::Right)
                while (!stk.empty() && stk.top().type == TokenType::Operator &&
                       getPrecedence(stk.top().as.ope()) > getPrecedence(t[i].as.ope()))
                {
                    rev.push_back(stk.top());
                    stk.pop();
                }
            stk.push(t[i]);
        }
    }
    while (!stk.empty())
    {
        rev.push_back(stk.top());
        stk.pop();
    }
    for (int i = 0; i < rev.size(); i++)
    {
        if (isValue(rev[i]))
            stk.push(rev[i]);
        if (rev[i].type == TokenType::Operator)
        {
            int arity = getArity(rev[i].as.ope());
            Token res;
            Situation si;
            if (arity == 1)
            {
                if (stk.empty())
                    return Situation::FailedCalaulation;
                Token right = stk.top();
                stk.pop();
                si = operate(res, rev[i].as.ope(), right, scope_level);
                if (si == Situation::Success)
                    stk.push(res);
                else
                    return si;
            }
            else if (arity == 2)
            {
                if (stk.empty())
                    return Situation::FailedCalaulation;
                Token right = stk.top();
                stk.pop();
                if (stk.empty())
                    return Situation::FailedCalaulation;
                Token left = stk.top();
                stk.pop();
                si = operate(res, rev[i].as.ope(), left, right, scope_level);
                if (si == Situation::Success)
                    stk.push(res);
                else
                    return si;
            }
        }
    }
    if (stk.size() != 1)
        return Situation::FailedCalaulation;
    v = stk.top();
    if (v.type == TokenType::Identifier && !location(v, scope_level))
        return Situation::VariableNotFound;
    return Situation::Success;
}

std::ostream &operator<<(std::ostream &os, const Expression &a)
{
    ValueType val = getTrueValueType(a.v, a.scope_level);
    Type ty = getTrueType(a.v, a.scope_level);

    switch (ty)
    {
    case Type::Null:
        os << "null";
        break;
    case Type::Function:
        os << val.Fun();
        break;
    default:
        break;
    case Type::Array: {
        os << val.Arr();
        break;
    }
    case Type::Number: {
        os << val.Num();
        break;
    }
    case Type::Object: {
        os << val.Obj();
        break;
    }
    case Type::String: {
        os << val.Str();
        break;
    }
    case Type::Reference: {
        os << val.Ref();
        break;
    }
    }
    return os;
}

Situation Expression::getBool(bool &res)
{
    if (!getCal(v, scope_level))
        return Situation::NotBoolean;
    res = toNumber(v, scope_level);
    return Situation::Success;
}
} // namespace Oblivia
