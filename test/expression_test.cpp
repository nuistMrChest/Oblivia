// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "runtime_test.h"

namespace Oblivia::Tests
{
struct NumericCase
{
    const char *source;
    float expected;
};

void PrintTo(const NumericCase &input, std::ostream *os)
{
    *os << input.source;
}

class Calculation : public Runtime, public testing::WithParamInterface<NumericCase>
{
};
TEST_P(Calculation, EvaluatesToNumber)
{
    number(GetParam().source, GetParam().expected);
}
INSTANTIATE_TEST_SUITE_P(Expression, Calculation,
                         testing::Values(NumericCase{"2+3*4", 14}, NumericCase{"(2+3)*4", 20}, NumericCase{"12/3/2", 2},
                                         NumericCase{"7%4", 3}, NumericCase{"!!5", 1}, NumericCase{"!0", 1},
                                         NumericCase{"2>1 && 0 || 4<=4", 1}, NumericCase{"1 || 0 && 0", 1},
                                         NumericCase{"3>=3", 1}, NumericCase{"2<1", 0}, NumericCase{"null==null", 1},
                                         NumericCase{"null!=0", 1}, NumericCase{R"(null=="null")", 0},
                                         NumericCase{R"(null=="")", 0}, NumericCase{R"("ab"+"cd"=="abcd")", 1}));

struct Failure
{
    const char *source;
    Situation status;
};

void PrintTo(const Failure &input, std::ostream *os)
{
    *os << input.source;
}

class ExpressionError : public Runtime, public testing::WithParamInterface<Failure>
{
};
TEST_P(ExpressionError, RejectsInvalidOperand)
{
    Expression e;
    EXPECT_EQ(evaluate(GetParam().source, e), GetParam().status) << GetParam().source;
}
INSTANTIATE_TEST_SUITE_P(
    Expression, ExpressionError,
    testing::Values(Failure{"1+", Situation::BadExpression}, Failure{"()", Situation::BadExpression},
                    Failure{"1 2", Situation::BadExpression}, Failure{"1=2", Situation::NotAssignable},
                    Failure{"unknown==null", Situation::VariableNotFound},
                    Failure{"null+1", Situation::NotCalcutalable}, Failure{"!null", Situation::NotCalcutalable},
                    Failure{"null<1", Situation::NotCalcutalable}, Failure{R"("abc"[3])", Situation::BadIndexing},
                    Failure{R"("a"[0-1])", Situation::BadIndexing}, Failure{"null()", Situation::BadFunctionCall}));

TEST_F(Runtime, ChainedAssignmentBindsRightToLeft)
{
    ASSERT_EQ(run("let a;"), Situation::Success);
    ASSERT_EQ(run("let b;"), Situation::Success);
    ASSERT_EQ(run("a=b=9;"), Situation::Success);
    number("a+b", 18);
    ASSERT_EQ(run("a%=4;"), Situation::Success);
    number("a", 1);
    number("b", 9);
}

TEST_F(Runtime, SnapshotSurvivesReassignment)
{
    ASSERT_EQ(run("let a=2;"), Situation::Success);
    Expression e;
    ASSERT_EQ(evaluate("a", e), Situation::Success);
    auto saved = snapshot(e.v, 1);
    ASSERT_EQ(run("a=null;"), Situation::Success);
    EXPECT_EQ(getType(e.v, 1), Type::Null);
    EXPECT_FLOAT_EQ(getValueType(saved, 1).Num().getFloatValue(), 2);
    bool result = false;
    EXPECT_EQ(e.getBool(result), Situation::NotBoolean);
}

TEST_F(Runtime, ArrayBoundsAndInvalidatedSlot)
{
    ASSERT_EQ(run("let a[1];"), Situation::Success);
    number("a[0]", 0);
    Expression e;
    EXPECT_EQ(evaluate("a[1]", e), Situation::BadIndexing);
    EXPECT_EQ(evaluate("a[0]+(a=3)", e), Situation::NotValue);
    number("a", 3);
}

TEST_F(Runtime, ReferencesExposeStoredAndResolvedTypes)
{
    ASSERT_EQ(run("let x=4;"), Situation::Success);
    ASSERT_EQ(run("borrow x,r;"), Situation::Success);
    ASSERT_EQ(run("borrow r,s;"), Situation::Success);
    Expression e;
    ASSERT_EQ(evaluate("s", e), Situation::Success);
    EXPECT_EQ(getType(e.v, 1), Type::Reference);
    EXPECT_EQ(getTrueType(e.v, 1), Type::Number);
    ASSERT_EQ(run("s*=3;"), Situation::Success);
    number("x", 12);
    ASSERT_EQ(run("r=5;"), Situation::Success);
    number("s", 5);
    number("x", 12);
}
} // namespace Oblivia::Tests
