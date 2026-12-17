// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Lexical tokens and folding of calls and subscripts.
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
/// Sequence of raw lexical fragments.
typedef std::vector<std::string> Words;

/// Reserved spellings used when distinguishing calls from syntax.
inline const Words keywords = {"let",   "print",    "scan",   "to",   "from",    "append", "if",  "else", "while",
                               "break", "continue", "borrow", "move", "include", "return", "ifn", "ofn",  "null"};

/// Lexical and evaluated token categories. NullLiteral represents source-level null.
enum class TokenType
{
    Null,        ///< Internal placeholder before classification.
    NullLiteral, ///< Explicit null value in source.

    Value, ///< Owned runtime snapshot, including call results.

    Number,
    Identifier,
    IOKeyword, ///< Reserved to, from or append outside string literals.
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

/// Write the printable representation to os and return the stream.
std::ostream &operator<<(std::ostream &os, const TokenType &a);

/// Split source text into raw words for processToken().
/// @param[out] r Ordered word fragments, including whitespace and delimiters.
/// @param a Source text from a file, dynamic statement or REPL line.
/// @return Status of the lexical pass.
Situation tokenize(Words &r, const std::string &a);

/// A source token or intermediate result with optional lifetime tracking.
struct Token
{
    /// Source spelling or encoded token sequence for a folded call.
    std::string str;
    /// Shared owner keeping a temporary result alive.
    std::shared_ptr<Variable> storage;
    /// Observer tracking an element or field across operand side effects.
    std::shared_ptr<Reference> slot;
    /// Zero-based source line.
    size_t line;
    /// Current type or dispatch tag.
    TokenType type;
    /// Tagged payload. Accessors require the matching active variant.
    struct TokenValue
    {
        std::variant<Number, Variable *, ArrayElement *, Attribute *, Operator, String, Object, Array, Reference,
                     FunctionCall>
            v; ///< Active variant payload.

        /// Access the number payload of the matching variant.
        Number &num();
        /// Access the variable payload of the matching variant.
        Variable &var();
        /// Access the element payload of the matching variant.
        ArrayElement &ele();
        /// Access the attribute payload of the matching variant.
        Attribute &att();
        /// Access the operator payload of the matching variant.
        Operator &ope();
        /// Access the string payload of the matching variant.
        String &str();
        /// Access the object payload of the matching variant.
        Object &obj();
        /// Access the array payload of the matching variant.
        Array &arr();
        /// Access the reference payload of the matching variant.
        Reference &ref();
        /// Access the call payload of the matching variant.
        FunctionCall &fc();

        /// Access the number payload of the matching variant.
        const Number &num() const;
        /// Access the variable payload of the matching variant.
        const Variable &var() const;
        /// Access the element payload of the matching variant.
        const ArrayElement &ele() const;
        /// Access the attribute payload of the matching variant.
        const Attribute &att() const;
        /// Access the operator payload of the matching variant.
        const Operator &ope() const;
        /// Access the string payload of the matching variant.
        const String &str() const;
        /// Access the object payload of the matching variant.
        const Object &obj() const;
        /// Access the array payload of the matching variant.
        const Array &arr() const;
        /// Access the reference payload of the matching variant.
        const Reference &ref() const;
        /// Access the call payload of the matching variant.
        const FunctionCall &fc() const;
    } as; ///< Payload selected by the token category.
    /// Create a placeholder at line zero.
    Token();
    /// Create a placeholder at zero-based line l.
    Token(size_t l);
};

/// Sequence of processed tokens in source order.
typedef std::vector<Token> Tokens;

/// Classify words, decode strings and fold subscripts and nested calls.
/// @param[out] r Processed tokens, valid on success.
/// @param a Raw words from tokenize().
/// @return Success or the first lexical or call syntax error.
Situation processToken(Tokens &r, const Words &a);

/// Reserved literal processing hook. Currently leaves the supplied output unchanged.
Situation processLiteral(Tokens &r, const Tokens &a);
} // namespace Oblivia

#endif
