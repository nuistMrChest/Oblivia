// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "../tokenize.h"
#include "../../Expression/expression.h"
#include "../../TypeSystem/function.h"
#include "../checker.h"
#include <algorithm>
#include <stack>
#include <string>
#include <utility>
#include <vector>

namespace Oblivia
{
std::ostream &operator<<(std::ostream &os, const TokenType &a)
{
    switch (a)
    {
    case TokenType::NullLiteral:
        return os << "NullLiteral";
    case TokenType::Null:
        os << "Null";
        break;
    case TokenType::Value:
        os << "Value";
        break;
    case TokenType::Number:
        os << "Number";
        break;
    case TokenType::IOKeyword:
        os << "IOKeyword";
        break;
    case TokenType::Identifier:
        os << "Identifier";
        break;
    case TokenType::Operator:
        os << "Operator";
        break;
    case TokenType::Paren:
        os << "Paren";
        break;
    case TokenType::Bracket:
        os << "Bracket";
        break;
    case TokenType::Brace:
        os << "Brace";
        break;
    case TokenType::Arrow:
        os << "Arrow";
        break;
    case TokenType::Colon:
        os << "Colon";
        break;
    case TokenType::Comma:
        os << "Comma";
        break;
    case TokenType::SemiColon:
        os << "SemiColon";
        break;
    case TokenType::BadToken:
        os << "MotherFucker";
        break;
    case TokenType::Variable:
        os << "Variable";
        break;
    case TokenType::ArrayElement:
        os << "ArrayElement";
        break;
    case TokenType::ObjectAttribute:
        os << "ObjectAttribute";
        break;
    case TokenType::FunctionCall:
        os << "FunctionCall";
        break;
    case TokenType::DoubleQuote:
        os << "DoubleQuote";
        break;
    case TokenType::BackSlash:
        os << "BackSlash";
        break;
    case TokenType::String:
        os << "String";
        break;
    case TokenType::Space:
        os << "Space";
        break;
    case TokenType::Caret:
        os << "Caret";
        break;
    case TokenType::At:
        os << "At";
        break;
    case TokenType::Object:
        os << "Object";
        break;
    case TokenType::Array:
        os << "Array";
        break;
    case TokenType::Reference:
        os << "Reference";
        break;
    case TokenType::LineBreak:
        os << "LineBreak";
        break;
    }
    return os;
}

Situation tokenize(Words &r, const std::string &a)
{
    TokenType type = TokenType::Null;
    TokenType last_type = TokenType::Null;
    std::string tmp = "";
    Words res;
    for (size_t i = 0; i < a.length(); i++)
    {
        if (isNumberChar(a[i]))
            type = TokenType::Number;
        else if (isOperatorChar(a[i]))
            type = TokenType::Operator;
        else if (isIdentifierChar(a[i]))
            type = TokenType::Identifier;
        else if (isBracketChar(a[i]))
            type = TokenType::Bracket;
        else if (isBraceChar(a[i]))
            type = TokenType::Brace;
        else if (isParenChar(a[i]))
            type = TokenType::Paren;
        else if (isColonChar(a[i]))
            type = TokenType::Colon;
        else if (isSemiColonChar(a[i]))
            type = TokenType::SemiColon;
        else if (isCommaChar(a[i]))
            type = TokenType::Comma;
        else if (isDoubleQuoteChar(a[i]))
            type = TokenType::DoubleQuote;
        else if (isBackSlashChar(a[i]))
            type = TokenType::BackSlash;
        else if (isSpaceChar(a[i]))
            type = TokenType::Space;
        else if (isCaretChar(a[i]))
            type = TokenType::Caret;
        else if (isAtChar(a[i]))
            type = TokenType::At;
        else if (a[i] == '\t' || a[i] == '\r')
        {
            if (!tmp.empty())
            {
                res.push_back(tmp);
                tmp.clear();
            }
            continue;
        }
        else if (a[i] == '\n')
            type = TokenType::LineBreak;
        else
            type = TokenType::Null;
        if (type != last_type && !tmp.empty())
        {
            res.push_back(tmp);
            tmp.clear();
        }
        tmp.push_back(a[i]);
        last_type = type;
    }
    if (!tmp.empty())
    {
        res.push_back(tmp);
    }

    Words final_res;
    while (!res.empty())
    {
        if (isCommaChar(res[0][0]) || isBracketChar(res[0][0]) || (res[0].length() >= 2 && res[0][1] == '!'))
            while (!res[0].empty())
            {
                std::string tmp_str;
                tmp_str += res[0][0];
                final_res.push_back(tmp_str);
                res[0].erase(0, 1);
            }
        else if (isParenChar(res[0][0]) || (res[0].length() >= 2 && res[0][1] == '!'))
            while (!res[0].empty())
            {
                std::string tmp_str;
                tmp_str += res[0][0];
                final_res.push_back(tmp_str);
                res[0].erase(0, 1);
            }
        else if (isSpaceChar(res[0][0]) || (res[0].length() >= 2 && res[0][1] == '!'))
            while (!res[0].empty())
            {
                std::string tmp_str;
                tmp_str += res[0][0];
                final_res.push_back(tmp_str);
                res[0].erase(0, 1);
            }
        else if (isDoubleQuoteChar(res[0][0]) || (res[0].length() >= 2 && res[0][1] == '!'))
            while (!res[0].empty())
            {
                std::string tmp_str;
                tmp_str += res[0][0];
                final_res.push_back(tmp_str);
                res[0].erase(0, 1);
            }
        else if (isBackSlashChar(res[0][0]) || (res[0].length() >= 2 && res[0][1] == '!'))
            while (!res[0].empty())
            {
                std::string tmp_str;
                tmp_str += res[0][0];
                final_res.push_back(tmp_str);
                res[0].erase(0, 1);
            }
        else if (isSemiColonChar(res[0][0]) || (res[0].length() >= 2 && res[0][1] == '!'))
            while (!res[0].empty())
            {
                std::string tmp_str;
                tmp_str += res[0][0];
                final_res.push_back(tmp_str);
                res[0].erase(0, 1);
            }
        else if (isBraceChar(res[0][0]) || (res[0].length() >= 2 && res[0][1] == '!'))
            while (!res[0].empty())
            {
                std::string tmp_str;
                tmp_str += res[0][0];
                final_res.push_back(tmp_str);
                res[0].erase(0, 1);
            }
        else if (res[0].length() >= 3 && res[0][1] != '!' && res[0][2] == '!')
        {
            std::string tmp_str;
            tmp_str += res[0][0];
            tmp_str += res[0][1];
            final_res.push_back(tmp_str);
            res[0].erase(0, 2);
            while (!res[0].empty())
            {
                tmp_str = "";
                tmp_str += res[0][0];
                final_res.push_back(tmp_str);
                res[0].erase(0, 1);
            }
        }
        else
        {
            final_res.push_back(res[0]);
            res.erase(res.begin());
        }
    }
    final_res.erase(std::remove(final_res.begin(), final_res.end(), ""), final_res.end());
    r = std::move(final_res);
    return Situation::Success;
}

static Situation foldCalls(Tokens &out, const Tokens &input);
Situation processToken(Tokens &r, const Words &a)
{
    Tokens tmpT;
    tmpT.clear();
    size_t line = 0;
    for (size_t i = 0; i < a.size(); i++)
    {
        Token tmp(line);
        tmp.str = a[i];
        if (isNumber(a[i]))
        {
            tmp.type = TokenType::Number;
            tmp.as.v = Number(a[i]);
        }
        else if (a[i][0] == '\n')
        {
            tmp.type = TokenType::LineBreak;
            line++;
        }
        else if (isSpace(a[i]))
            tmp.type = TokenType::Space;
        else if (isIdentifier(a[i]))
            tmp.type =
                (a[i] == "to" || a[i] == "from" || a[i] == "append") ? TokenType::IOKeyword : TokenType::Identifier;
        else if (isOperator(a[i]))
        {
            tmp.type = TokenType::Operator;
            tmp.as.v = toOperator(a[i]);
        }
        else if (isParen(a[i]))
            tmp.type = TokenType::Paren;
        else if (isBracket(a[i]))
            tmp.type = TokenType::Bracket;
        else if (isBrace(a[i]))
            tmp.type = TokenType::Brace;
        else if (isColon(a[i]))
            tmp.type = TokenType::Colon;
        else if (isComma(a[i]))
            tmp.type = TokenType::Comma;
        else if (isSemiColon(a[i]))
            tmp.type = TokenType::SemiColon;
        else if (isBackSlash(a[i]))
            tmp.type = TokenType::BackSlash;
        else if (isDoubleQuote(a[i]))
            tmp.type = TokenType::DoubleQuote;
        else if (isCaret(a[i]))
            tmp.type = TokenType::Caret;
        else if (isAt(a[i]))
            tmp.type = TokenType::At;
        else
            tmp.type = TokenType::Null;
        tmpT.push_back(tmp);
    }
    for (size_t i = 0; i < tmpT.size(); i++)
    {
        if (tmpT[i].type == TokenType::BackSlash)
        {
            if (i + 1 >= tmpT.size())
                return Situation::BadEscape;
            tmpT[i + 1].str.insert(0, "\\");
            tmpT[i + 1].type = TokenType::Null;
            tmpT.erase(tmpT.begin() + i);
        }
    }
    for (size_t i = 0; i < tmpT.size();)
    {
        if (tmpT[i].type == TokenType::DoubleQuote)
        {
            size_t start = i;
            size_t j = i + 1;
            std::string tmpS;
            while (j < tmpT.size() && tmpT[j].type != TokenType::DoubleQuote)
            {
                tmpS += tmpT[j].str;
                j++;
            }
            if (j >= tmpT.size())
            {
                return Situation::BadString;
                break;
            }
            tmpT[j].str = tmpS;
            tmpT[j].type = TokenType::String;

            for (size_t k = 0; k < tmpT[j].str.length(); k++)
            {
                if (tmpT[j].str[k] == '\\')
                {
                    if (k + 1 >= tmpT[j].str.length())
                        return Situation::BadEscape;
                    switch (tmpT[j].str[k + 1])
                    {
                    case 'n':
                        tmpT[j].str[k + 1] = '\n';
                        break;
                    case '\"':
                        break;
                    case 'a':
                        tmpT[j].str[k + 1] = '\a';
                        break;
                    case 'b':
                        tmpT[j].str[k + 1] = '\b';
                        break;
                    case 'f':
                        tmpT[j].str[k + 1] = '\f';
                        break;
                    case 'r':
                        tmpT[j].str[k + 1] = '\r';
                        break;
                    case 't':
                        tmpT[j].str[k + 1] = '\t';
                        break;
                    case 'v':
                        tmpT[j].str[k + 1] = '\v';
                        break;
                    case '\\':
                        break;
                    default:
                        return Situation::BadEscape;
                    }
                    tmpT[j].str.erase(k, 1);
                }
            }

            tmpT[j].as.v = String(tmpT[j].str);
            tmpT[j].str = "\"" + tmpS + "\"";

            tmpT.erase(tmpT.begin() + start, tmpT.begin() + j);
            i = start + 1;
            continue;
        }
        ++i;
    }

    for (size_t i = 0; i < tmpT.size(); i++)
    {
        if (tmpT[i].type != TokenType::String && tmpT[i].str.length() >= 1)
        {
            for (size_t j = 0; j < tmpT[i].str.size(); j++)
            {
                if (j + 1 < tmpT[i].str.size() && tmpT[i].str[j] == '/')
                {
                    if (tmpT[i].str[j + 1] == '/')
                    {
                        tmpT[i].str.erase(tmpT[i].str.begin() + j, tmpT[i].str.end());
                        if (i + 1 < tmpT.size())
                            while (i + 1 < tmpT.size() && tmpT[i + 1].type != TokenType::LineBreak)
                                tmpT.erase(tmpT.begin() + i + 1);
                    }
                    else if (tmpT[i].str[j + 1] == '*')
                    {
                        size_t end = tmpT[i].str.size() - 1;
                        bool ended = false;
                        for (size_t k = j + 1; k < tmpT[i].str.size(); k++)
                            if (k + 1 < tmpT[i].str.size() && tmpT[i].str[k] == '*' && tmpT[i].str[k + 1] == '/')
                            {
                                end = k + 1;
                                ended = true;
                                break;
                            }
                        tmpT[i].str.erase(tmpT[i].str.begin() + j, tmpT[i].str.begin() + end + 1);
                        bool remain = false;
                        if (!ended)
                        {
                            bool truely_ended = false;
                            while (i + 1 < tmpT.size())
                            {
                                for (size_t k = 0; k < tmpT[i + 1].str.size(); k++)
                                    if (k + 1 < tmpT[i + 1].str.size() && tmpT[i + 1].str[k] == '*' &&
                                        tmpT[i + 1].str[k + 1] == '/')
                                    {
                                        tmpT[i + 1].str.erase(tmpT[i + 1].str.begin(), tmpT[i + 1].str.begin() + k + 2);
                                        truely_ended = true;
                                        if (tmpT[i + 1].str.size() > 0)
                                            remain = true;
                                        break;
                                    }
                                if (truely_ended)
                                    break;
                                else
                                    tmpT.erase(tmpT.begin() + i + 1);
                            }
                        }
                        if (remain)
                        {
                            tmpT[i].str += tmpT[i + 1].str;
                            tmpT.erase(tmpT.begin() + i + 1);
                            tmpT[i].type = TokenType::Operator;
                            tmpT[i].as.v = toOperator(tmpT[i].str);
                        }
                    }
                }
                else if (tmpT[i].str[0] == '#' && (i == 0 || [&] {
                             size_t prev = i;
                             while (prev && tmpT[prev - 1].type == TokenType::Space)
                                 --prev;
                             return prev == 0 || tmpT[prev - 1].type == TokenType::LineBreak ||
                                    tmpT[prev - 1].type == TokenType::SemiColon ||
                                    tmpT[prev - 1].type == TokenType::Brace;
                         }()))
                {
                    tmpT[i].str.erase(tmpT[i].str.begin() + j, tmpT[i].str.end());
                    if (i + 1 < tmpT.size())
                        while (i + 1 < tmpT.size() && tmpT[i + 1].type != TokenType::LineBreak)
                            tmpT.erase(tmpT.begin() + i + 1);
                }
            }
        }
    }

    for (size_t i = 0; i < tmpT.size(); i++)
        if (isOperator(tmpT[i].str))
        {
            tmpT[i].type = TokenType::Operator;
            tmpT[i].as.v = toOperator(tmpT[i].str);
        }
        else if (tmpT[i].str == "null")
            tmpT[i].type = TokenType::NullLiteral;

    tmpT.erase(
        std::remove_if(tmpT.begin(), tmpT.end(),
                       [](const Token &a) { return a.str == "" || a.str == " " || a.type == TokenType::LineBreak; }),
        tmpT.end());

    int in_ind = 0;
    for (auto it = tmpT.begin(); it != tmpT.end(); it++)
    {
        if (in_ind && it->str == "]")
        {
            --in_ind;
            it->str = ")";
            it->type = TokenType::Paren;
        }
        if (!(it == tmpT.begin() || ((it - 1)->type == TokenType::At || (it - 1)->type == TokenType::Caret)))
            if (it->str == "[")
            {
                ++in_ind;
                it->str = "(";
                it->type = TokenType::Paren;
                Token sharp;
                sharp.str = "#";
                sharp.type = TokenType::Operator;
                sharp.as.v = Operator::ElementIndexing;
                it = tmpT.insert(it, sharp);
                it++;
            }
    }
    r.clear();
    return foldCalls(r, tmpT);
}

Token::Token()
{
    str = "";
    line = 0;
    type = TokenType::Null;
}

Token::Token(size_t l)
{
    str = "";
    line = l;
    type = TokenType::Null;
}

Number &Token::TokenValue::num()
{
    if (!std::holds_alternative<Number>(v))
        v.emplace<Number>();
    return std::get<Number>(v);
}

Variable &Token::TokenValue::var()
{
    return *std::get<Variable *>(v);
}

ArrayElement &Token::TokenValue::ele()
{
    return *std::get<ArrayElement *>(v);
}

Attribute &Token::TokenValue::att()
{
    return *std::get<Attribute *>(v);
}

Operator &Token::TokenValue::ope()
{
    return std::get<Operator>(v);
}

String &Token::TokenValue::str()
{
    return std::get<String>(v);
}

Object &Token::TokenValue::obj()
{
    return std::get<Object>(v);
}

Array &Token::TokenValue::arr()
{
    return std::get<Array>(v);
}

Reference &Token::TokenValue::ref()
{
    return std::get<Reference>(v);
}

FunctionCall &Token::TokenValue::fc()
{
    return std::get<FunctionCall>(v);
}

const Number &Token::TokenValue::num() const
{
    return std::get<Number>(v);
}

const Variable &Token::TokenValue::var() const
{
    return *std::get<Variable *>(v);
}

const ArrayElement &Token::TokenValue::ele() const
{
    return *std::get<ArrayElement *>(v);
}

const Attribute &Token::TokenValue::att() const
{
    return *std::get<Attribute *>(v);
}

const Operator &Token::TokenValue::ope() const
{
    return std::get<Operator>(v);
}

const String &Token::TokenValue::str() const
{
    return std::get<String>(v);
}

const Object &Token::TokenValue::obj() const
{
    return std::get<Object>(v);
}

const Array &Token::TokenValue::arr() const
{
    return std::get<Array>(v);
}

const Reference &Token::TokenValue::ref() const
{
    return std::get<Reference>(v);
}

const FunctionCall &Token::TokenValue::fc() const
{
    return std::get<FunctionCall>(v);
}

Situation createObject(Token &res, const Tokens &a)
{
    return Situation::Test;
}

Situation createArray(Token &res, const Tokens &a)
{
    return Situation::Test;
}

Situation processLiteral(Tokens &r, const Tokens &a)
{
    return Situation::Success;
}

static Situation foldCalls(Tokens &out, const Tokens &input)
{
    for (size_t i = 0; i < input.size(); ++i)
    {
        if (input[i].str == ")")
            return Situation::UnpairedParen;
        if (input[i].str != "(")
        {
            out.push_back(input[i]);
            continue;
        }
        size_t end = i + 1;
        int depth = 1;
        for (; end < input.size(); ++end)
        {
            if (input[end].str == "(")
                ++depth;
            if (input[end].str == ")" && --depth == 0)
                break;
        }
        if (end == input.size())
            return Situation::UnpairedParen;
        bool declaration = out.size() >= 2 && out[out.size() - 2].str == "ifn";
        bool call =
            !declaration && !out.empty() &&
            ((out.back().type == TokenType::Identifier && !isKeyWord(out.back().str)) || out.back().str == ")" ||
             out.back().type == TokenType::NullLiteral || out.back().type == TokenType::FunctionCall);
        if (!call)
        {
            out.push_back(input[i]);
            auto status = foldCalls(out, Tokens(input.begin() + i + 1, input.begin() + end));
            if (status != Situation::Success)
                return status;
            out.push_back(input[end]);
        }
        else
        {
            size_t start = out.size() - 1;
            if (out[start].str == ")")
            {
                int balance = 1;
                while (start > 0 && balance)
                {
                    --start;
                    if (out[start].str == ")")
                        ++balance;
                    if (out[start].str == "(")
                        --balance;
                }
                if (balance)
                    return Situation::UnpairedParen;
            }
            while (start >= 2 && (out[start - 1].str == "->" || out[start - 1].str == "#"))
                start -= 2;
            Tokens target(out.begin() + start, out.end());
            if (!isExpression(target))
                return Situation::BadFunctionCall;
            FunctionCall fn;
            fn.target = std::make_shared<Expression>(target, 0);
            Token folded(target.front().line);
            folded.type = TokenType::FunctionCall;
            // Length prefixes preserve token boundaries for function equality.
            auto append = [&](const Token &t) {
                folded.str += std::to_string(int(t.type)) + ":" + std::to_string(t.str.size()) + ":" + t.str;
            };
            for (auto &t : target)
                append(t);
            for (size_t k = i; k <= end; ++k)
                append(input[k]);
            out.resize(start);
            size_t begin = i + 1;
            depth = 0;
            for (size_t k = begin; k <= end && i + 1 != end; ++k)
            {
                if (k == end || (input[k].type == TokenType::Comma && depth == 0))
                {
                    Tokens arg;
                    auto status = foldCalls(arg, Tokens(input.begin() + begin, input.begin() + k));
                    if (status != Situation::Success)
                        return status;
                    if (!isExpression(arg))
                        return Situation::BadArgument;
                    fn.arguments.emplace_back(arg, 0);
                    begin = k + 1;
                }
                else if (input[k].str == "(")
                    ++depth;
                else if (input[k].str == ")")
                    --depth;
            }
            folded.as.v = fn;
            out.push_back(folded);
        }
        i = end;
    }
    return Situation::Success;
}
} // namespace Oblivia
