// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#ifndef TOKENIZE_H
#define TOKENIZE_H

#include "../Situation/situation.h"
#include "../TypeSystem/type_system.h"
#include <iostream>
#include <memory>
#include <string>
#include <variant>
#include <vector>

namespace Oblivia
{
typedef std::vector<std::string> Words;

inline const Words keywords = {"let",    "print", "scan",    "if",     "else", "while", "break", "continue",
                               "borrow", "move",  "include", "return", "ifn",  "ofn",   "null"};

enum class TokenType
{
    Null,
    NullLiteral,

    Value,

    Number,
    Identifier,
    Operator,
    Paren,
    Bracket,
    Brace,
    Arrow,
    Colon,
    Comma,
    SemiColon,

    BadToken,

    Variable,
    ArrayElement,
    ObjectAttribute,
    FunctionCall,

    DoubleQuote,
    BackSlash,
    String,
    Space,

    Caret,
    At,

    Object,
    Array,

    Reference,

    LineBreak
};

std::ostream &operator<<(std::ostream &os, const TokenType &a);

Situation tokenize(Words &r, const std::string &a);

struct Token
{
    std::string str;
    // Own temporary results and track element lifetimes across later operand side effects.
    std::shared_ptr<Variable> storage;
    std::shared_ptr<Reference> slot;
    size_t line;
    TokenType type;
    struct TokenValue
    {
        std::variant<Number, Variable *, ArrayElement *, Attribute *, Operator, String, Object, Array, Reference,
                     FunctionCall>
            v;

        Number &num();
        Variable &var();
        ArrayElement &ele();
        Attribute &att();
        Operator &ope();
        String &str();
        Object &obj();
        Array &arr();
        Reference &ref();
        FunctionCall &fc();

        const Number &num() const;
        const Variable &var() const;
        const ArrayElement &ele() const;
        const Attribute &att() const;
        const Operator &ope() const;
        const String &str() const;
        const Object &obj() const;
        const Array &arr() const;
        const Reference &ref() const;
        const FunctionCall &fc() const;
    } as;
    Token();
    Token(size_t l);
};

typedef std::vector<Token> Tokens;

Situation processToken(Tokens &r, const Words &a);

Situation processLiteral(Tokens &r, const Tokens &a);
} // namespace Oblivia

#endif
