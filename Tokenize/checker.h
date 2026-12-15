// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Character and word predicates used by the lexer.
#ifndef CHECKER_H
#define CHECKER_H

#include <string>
#include <vector>

namespace Oblivia
{
/// Check whether the word matches a decimal number.
bool isNumber(const std::string &a);
/// Check whether the character can occur in a decimal number.
bool isNumberChar(char a);

/// Check whether the word matches an identifier made of letters and underscores.
bool isIdentifier(const std::string &a);
/// Check whether the character can occur in an identifier made of letters and underscores.
bool isIdentifierChar(char a);

/// Check whether the word matches an operator.
bool isOperator(const std::string &a);
/// Check whether the character can occur in an operator.
bool isOperatorChar(char a);

/// Check whether the word matches a round parenthesis.
bool isParen(const std::string &a);
/// Check whether the character can occur in a round parenthesis.
bool isParenChar(char a);

/// Check whether the word matches a square bracket.
bool isBracket(const std::string &a);
/// Check whether the character can occur in a square bracket.
bool isBracketChar(char a);

/// Check whether the word matches a curly brace.
bool isBrace(const std::string &a);
/// Check whether the character can occur in a curly brace.
bool isBraceChar(char a);

/// Check whether the word matches the attribute arrow.
bool isArrow(const std::string &a);

/// Check whether the word matches a colon.
bool isColon(const std::string &a);
/// Check whether the character can occur in a colon.
bool isColonChar(char a);

/// Check whether the word matches a comma.
bool isComma(const std::string &a);
/// Check whether the character can occur in a comma.
bool isCommaChar(char a);

/// Check whether the word matches a semicolon.
bool isSemiColon(const std::string &a);
/// Check whether the character can occur in a semicolon.
bool isSemiColonChar(char a);

/// Check whether the word matches a language keyword.
bool isKeyWord(const std::string &a);

/// Check whether the character can occur in a double quote.
bool isDoubleQuoteChar(char a);
/// Check whether the word matches a double quote.
bool isDoubleQuote(const std::string &a);

/// Check whether the character can occur in a backslash.
bool isBackSlashChar(char a);
/// Check whether the word matches a backslash.
bool isBackSlash(const std::string &a);

/// Check whether the character can occur in an ASCII space.
bool isSpaceChar(char a);
/// Check whether the word matches an ASCII space.
bool isSpace(const std::string &a);

/// Check whether the character can occur in a caret.
bool isCaretChar(char a);
/// Check whether the word matches a caret.
bool isCaret(const std::string &a);

/// Check whether the character can occur in an at sign.
bool isAtChar(char a);
/// Check whether the word matches an at sign.
bool isAt(const std::string &a);
} // namespace Oblivia

#endif
