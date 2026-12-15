// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "Tokenize/checker.h"
#include "repl.h"
#include "runtime_test.h"

namespace Oblivia::Tests
{
TEST(Lexer, IdentifierAndNumberBoundaries)
{
    EXPECT_TRUE(isIdentifier("_fee"));
    EXPECT_FALSE(isIdentifier("fee2"));
    EXPECT_FALSE(isIdentifier("a-b"));
    EXPECT_TRUE(isNumber("3.125"));
    EXPECT_FALSE(isNumber(""));
    EXPECT_FALSE(isNumber("1.2.3"));
    EXPECT_FALSE(isNumber("-1"));
    EXPECT_TRUE(isKeyWord("null"));
    EXPECT_TRUE(isKeyWord("ofn"));
    EXPECT_FALSE(isKeyWord("Null"));
}

TEST(Lexer, CommentsAndDelimitersInsideStrings)
{
    Tokens t;
    ASSERT_EQ(lex(R"(# ignore
print "a[0] // # /* */"; // skip
/* comment */ print null;)",
                  t),
              Situation::Success);
    ASSERT_EQ(t.size(), 6u);
    EXPECT_EQ(t[1].as.str().getCont(), "a[0] // # /* */");
    EXPECT_EQ(t[1].line, 1u);
    EXPECT_EQ(t[4].type, TokenType::NullLiteral);
}

TEST(Lexer, EscapesAndEmptyArgument)
{
    Tokens t;
    ASSERT_EQ(lex(R"("" "\a\b\f\r\v\t\n\"\\")", t), Situation::Success);
    ASSERT_EQ(t.size(), 2u);
    EXPECT_TRUE(t.front().as.str().getCont().empty());
    EXPECT_EQ(t.back().as.str().getCont(), "\a\b\f\r\v\t\n\"\\");
}

TEST(Lexer, CallsFoldButDefinitionAndGroupingRemain)
{
    Tokens t;
    ASSERT_EQ(lex("ifn f(x){return g((x+1),h(),3);}", t), Situation::Success);
    ASSERT_EQ(t.size(), 10u);
    EXPECT_EQ(t[1].type, TokenType::Identifier);
    EXPECT_EQ(t[2].type, TokenType::Paren);
    ASSERT_EQ(t[7].type, TokenType::FunctionCall);
    EXPECT_EQ(t[7].as.fc().arguments.size(), 3u);
    EXPECT_NE(t[7].as.fc().target, nullptr);
}

TEST(Lexer, SubscriptBecomesIndexOperatorAndGroup)
{
    Tokens t;
    ASSERT_EQ(lex("a[i+1]", t), Situation::Success);
    ASSERT_EQ(t.size(), 7u);
    EXPECT_EQ(t[1].as.ope(), Operator::ElementIndexing);
    EXPECT_EQ(t[2].str, "(");
    EXPECT_EQ(t.back().str, ")");
}

struct InvalidInput
{
    const char *text;
    Situation error;
};

void PrintTo(const InvalidInput &input, std::ostream *os)
{
    *os << input.text;
}

class BadTokenSequence : public testing::TestWithParam<InvalidInput>
{
};
TEST_P(BadTokenSequence, ReportsFirstDiagnostic)
{
    Tokens tokens;
    EXPECT_EQ(lex(GetParam().text, tokens), GetParam().error) << GetParam().text;
}
INSTANTIATE_TEST_SUITE_P(
    Lexer, BadTokenSequence,
    testing::Values(InvalidInput{"f(", Situation::UnpairedParen}, InvalidInput{"f())", Situation::UnpairedParen},
                    InvalidInput{"f(,1)", Situation::BadArgument}, InvalidInput{"f(1,)", Situation::BadArgument},
                    InvalidInput{"f(g(1,),2)", Situation::BadArgument}, InvalidInput{"f(1,,3)", Situation::BadArgument},
                    InvalidInput{"\"oops", Situation::BadString}, InvalidInput{R"("\q")", Situation::BadEscape}));

TEST(Operators, AllSpellingsAndBindingRules)
{
    struct Entry
    {
        const char *text;
        Operator op;
        int precedence;
    };
    const Entry entries[] = {{"+", Operator::Addition, 5},
                             {"-", Operator::Subtraction, 5},
                             {"*", Operator::Multiplication, 6},
                             {"/", Operator::Division, 6},
                             {"%", Operator::Modulo, 6},
                             {"=", Operator::Assignment, 0},
                             {"==", Operator::Equality, 3},
                             {"!=", Operator::Inequality, 3},
                             {">", Operator::GreaterThan, 4},
                             {"<", Operator::LessThan, 4},
                             {">=", Operator::GreaterThanOrEqualTo, 4},
                             {"<=", Operator::LessThanOrEqualTo, 4},
                             {"&&", Operator::And, 2},
                             {"||", Operator::Or, 1},
                             {"!", Operator::Not, 7},
                             {"#", Operator::ElementIndexing, 8},
                             {"->", Operator::AttributeDereferencing, 8},
                             {"+=", Operator::AdditionAssignment, 0},
                             {"-=", Operator::SubtractionAssignment, 0},
                             {"*=", Operator::MultiplicationAssignment, 0},
                             {"/=", Operator::DivisionAssignment, 0},
                             {"%=", Operator::ModuloAssignment, 0}};
    for (auto [text, op, precedence] : entries)
    {
        SCOPED_TRACE(text);
        EXPECT_TRUE(isOperator(text));
        EXPECT_EQ(toOperator(text), op);
        EXPECT_EQ(getPrecedence(op), precedence);
        EXPECT_EQ(getArity(op), op == Operator::Not ? 1 : 2);
        EXPECT_EQ(getAssociativity(op),
                  precedence == 0 || op == Operator::Not ? Associativity::Right : Associativity::Left);
    }
    EXPECT_EQ(toOperator("**"), Operator::NotOperator);
}

TEST(Operators, DiagnosticPrintsOnlySelectedName)
{
    std::ostringstream output;
    output << Operator::Addition;
    EXPECT_EQ(output.str(), "Addition");
}

TEST(Repl, OnlyExactCommandsAreRecognized)
{
    const std::pair<const char *, Command> commands[] = {{"/help", Command::Help},
                                                         {"/exit", Command::Exit},
                                                         {"/scope", Command::Scope},
                                                         {"/scope_up", Command::ScopeUp},
                                                         {"/scope_down", Command::ScopeDown},
                                                         {"/list_variables", Command::LiseVariables}};
    for (auto [name, command] : commands)
    {
        EXPECT_TRUE(isCommand(name));
        EXPECT_EQ(toCommand(name), command);
    }
    EXPECT_FALSE(isCommand("/exit;"));
    EXPECT_EQ(toCommand("print 1;"), Command::Null);
}
} // namespace Oblivia::Tests
