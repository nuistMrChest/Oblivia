// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Shared test helpers for isolated interpreter sessions.
#pragma once
#include "Statement/statement.h"
#include <gtest/gtest.h>
#include <sstream>

namespace Oblivia::Tests
{
/// Run both lexer stages, preserving the first diagnostic.
inline Situation lex(const std::string &source, Tokens &tokens)
{
    Words words;
    auto status = tokenize(words, source);
    return status == Situation::Success ? processToken(tokens, words) : status;
}

/// Execute statements in a persistent level-one scope for one test only.
class Runtime : public testing::Test
{
  protected:
    /// Release registered bindings even if an assertion aborted the test.
    void TearDown() override
    {
        EXPECT_TRUE(Variable::frames.empty());
        Variable::frames.clear();
        Variable::clearScope(0);
    }

    /// Validate, build and execute one statement without the REPL.
    Situation run(const std::string &source)
    {
        Tokens tokens;
        auto status = lex(source, tokens);
        if (status != Situation::Success)
            return status;
        if (!isStatement(tokens))
            return Situation::BadStatement;
        std::unique_ptr<Statement> statement;
        status = buildStatement(statement, 1, tokens);
        if (status != Situation::Success)
            return status;
        ExecuteResult signal = ExecuteResult::Other;
        Expression ret;
        return statement->execute(ret, signal);
    }

    /// Evaluate a standalone expression in the current test session.
    Situation evaluate(const std::string &source, Expression &expr)
    {
        Tokens tokens;
        auto status = lex(source, tokens);
        if (status != Situation::Success)
            return status;
        if (!isExpression(tokens))
            return Situation::BadExpression;
        expr = Expression(tokens, 1);
        return expr.calculate();
    }

    /// Check the numeric type and compare the result at float precision.
    /// For exact large integers, evaluate an equality expression and check for one.
    void number(const std::string &source, float expected)
    {
        SCOPED_TRACE(source);
        Expression expr;
        ASSERT_EQ(evaluate(source, expr), Situation::Success);
        ASSERT_EQ(getTrueType(expr.v, 1), Type::Number);
        EXPECT_FLOAT_EQ(getTrueValueType(expr.v, 1).Num().getFloatValue(), expected);
    }
};

/// Temporarily redirect a standard stream and restore it on scope exit.
struct Redirect
{
    std::ios &stream;         ///< Borrowed stream, which must outlive the guard.
    std::streambuf *previous; ///< Original buffer.
    /// Install a borrowed replacement buffer.
    Redirect(std::ios &s, std::streambuf *buffer) : stream(s), previous(s.rdbuf(buffer))
    {
    }
    /// Restore the previous buffer.
    ~Redirect()
    {
        stream.rdbuf(previous);
    }
};
} // namespace Oblivia::Tests
