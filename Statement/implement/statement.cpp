// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "../statement.h"

namespace Oblivia
{
std::ostream &operator<<(std::ostream &os, const StatementType &a)
{
    switch (a)
    {
    case StatementType::Null:
        os << "Null";
        break;
    case StatementType::Expr:
        os << "Expr";
        break;
    case StatementType::Let:
        os << "Let";
        break;
    case StatementType::Print:
        os << "Print";
        break;
    case StatementType::Scan:
        os << "Scan";
        break;
    case StatementType::If:
        os << "If";
        break;
    case StatementType::Else:
        os << "Else";
        break;
    case StatementType::While:
        os << "While";
        break;
    case StatementType::Block:
        os << "Block";
        break;
    case StatementType::OFn:
        return os << "OFn";
    case StatementType::IFn:
        os << "IFn";
        break;
    case StatementType::Break:
        os << "Break";
        break;
    case StatementType::Continue:
        os << "Continue";
        break;
    case StatementType::Execute:
        os << "Execute";
        break;
    case StatementType::Move:
        os << "Move";
        break;
    case StatementType::Borrow:
        os << "Borrow";
        break;
    case StatementType::Include:
        os << "Include";
        break;
    case StatementType::Return:
        os << "Return";
        break;
    }
    return os;
}

Statement::Statement() : scope_level(0)
{
    type = StatementType::Null;
}

StatementType getStateType(const Tokens &a)
{
    if (a.size() < 1)
        return StatementType::Null;
    if (a[0].str == "{")
        return StatementType::Block;
    else if (a[0].str == "let")
        return StatementType::Let;
    else if (a[0].str == "print")
        return StatementType::Print;
    else if (a[0].str == "scan")
        return StatementType::Scan;
    else if (a[0].str == "if")
        return StatementType::If;
    else if (a[0].str == "else")
        return StatementType::Else;
    else if (a[0].str == "while")
        return StatementType::While;
    else if (a[0].str == "ofn")
        return StatementType::OFn;
    else if (a[0].str == "ifn")
        return StatementType::IFn;
    else if (a[0].str == "break")
        return StatementType::Break;
    else if (a[0].str == "continue")
        return StatementType::Continue;
    else if (a[0].str == "execute")
        return StatementType::Execute;
    else if (a[0].str == "move")
        return StatementType::Move;
    else if (a[0].str == "borrow")
        return StatementType::Borrow;
    else if (a[0].str == "include")
        return StatementType::Include;
    else if (a[0].str == "return")
        return StatementType::Return;
    else
        return StatementType::Expr;
}

std::ostream &operator<<(std::ostream &os, const Statement &a)
{
    for (int i = 0; i < a.tokens.size(); i++)
    {
        os << a.tokens[i].str;
        if (i != a.tokens.size() - 1)
            os << " ";
    }
    return os;
}

Situation buildStatement(std::unique_ptr<Statement> &r, size_t l, const Tokens &t)
{
    StatementType type = getStateType(t);
    switch (type)
    {
    case StatementType::Null:
        return Situation::BadStatement;
    case StatementType::Expr:
        r = std::make_unique<Expr>(l, t);
        break;
    case StatementType::Let:
        r = std::make_unique<Let>(l, t);
        break;
    case StatementType::Print:
        r = std::make_unique<Print>(l, t);
        break;
    case StatementType::Scan:
        r = std::make_unique<Scan>(l, t);
        break;
    case StatementType::If:
        r = std::make_unique<If>();
        r->tokens = t;
        r->scope_level = l;
        return r->build();
    case StatementType::Else:
        r = std::make_unique<Else>();
        r->tokens = t;
        r->scope_level = l;
        return r->build();
    case StatementType::While:
        r = std::make_unique<While>();
        r->tokens = t;
        r->scope_level = l;
        return r->build();
    case StatementType::Block:
        r = std::make_unique<Block>();
        r->tokens = t;
        r->scope_level = l;
        return r->build();
    case StatementType::IFn:
        r = std::make_unique<IFn>();
        r->scope_level = l;
        r->tokens = t;
        return r->build();
    case StatementType::OFn:
        r = std::make_unique<OFn>(l, t);
        return r->build();
    case StatementType::Break:
        r = std::make_unique<Break>(l, t);
        break;
    case StatementType::Continue:
        r = std::make_unique<Continue>(l, t);
        break;
    case StatementType::Execute:
        r = std::make_unique<Execute>(l, t);
        break;
    case StatementType::Move:
        r = std::make_unique<Move>(l, t);
        break;
    case StatementType::Borrow:
        r = std::make_unique<Borrow>(l, t);
        break;
    case StatementType::Include:
        r = std::make_unique<Include>(l, t);
        break;
    case StatementType::Return:
        r = std::make_unique<Return>(l, t);
        break;
    default:
        return Situation::Success;
    }
    return Situation::Success;
}

bool isStatement(const Tokens &t)
{
    switch (getStateType(t))
    {
    case StatementType::Expr:
        return Expr::isLegal(t);
    case StatementType::Let:
        return Let::isLegal(t);
    case StatementType::Print:
        return Print::isLegal(t);
    case StatementType::Scan:
        return Scan::isLegal(t);
    case StatementType::If:
        return If::isLegal(t);
    case StatementType::Else:
        return Else::isLegal(t);
    case StatementType::While:
        return While::isLegal(t);
    case StatementType::Block:
        return Block::isLegal(t);
    case StatementType::IFn:
        return IFn::isLegal(t);
    case StatementType::OFn:
        return OFn::isLegal(t);
    case StatementType::Break:
        return Break::isLegal(t);
    case StatementType::Continue:
        return Continue::isLegal(t);
    case StatementType::Execute:
        return Execute::isLegal(t);
    case StatementType::Borrow:
        return Borrow::isLegal(t);
    case StatementType::Move:
        return Move::isLegal(t);
    case StatementType::Include:
        return Include::isLegal(t);
    case StatementType::Return:
        return Return::isLegal(t);
    default:
        return false;
    }
}
} // namespace Oblivia
