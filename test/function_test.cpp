// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "runtime_test.h"

namespace Oblivia::Tests
{
TEST_F(Runtime, RecursionPreservesCallerAndUnwindsFrames)
{
    ASSERT_EQ(run("let n=5;"), Situation::Success);
    ASSERT_EQ(run("ifn fact(n){if n<=1:return 1;return n*fact(n-1);}"), Situation::Success);
    number("fact(n)", 120);
    number("fact(3)", 6);
    number("n", 5);
    EXPECT_TRUE(Variable::frames.empty());
    EXPECT_EQ(Variable::variables.size(), 2u);
}

TEST_F(Runtime, DynamicLookupAndFunctionArguments)
{
    ASSERT_EQ(run("let x=3;"), Situation::Success);
    ASSERT_EQ(run("ifn read(){return x;}"), Situation::Success);
    ASSERT_EQ(run("ifn apply(f,x){return f();}"), Situation::Success);
    number("apply(read,17)", 17);
    number("read()", 3);
}

TEST_F(Runtime, CloneAndBorrowPreserveDifferentIdentities)
{
    ASSERT_EQ(run("ifn f(x){return x+1;}"), Situation::Success);
    ASSERT_EQ(run("let copy=f;"), Situation::Success);
    ASSERT_EQ(run("borrow f,r;"), Situation::Success);
    ASSERT_EQ(run("borrow r,rr;"), Situation::Success);
    auto original = Variable::find("f", 1);
    auto copy = Variable::find("copy", 1);
    auto alias = Variable::find("rr", 1);
    ASSERT_NE(original, nullptr);
    ASSERT_NE(copy, nullptr);
    ASSERT_NE(alias, nullptr);
    EXPECT_NE(&original->as.Fun(), &copy->as.Fun());
    EXPECT_EQ(resolve(&alias->as), &original->as);
    number("rr(3)+(copy)(4)", 9);
    ASSERT_EQ(run("f=0;"), Situation::Success);
    EXPECT_EQ(run("rr(3);"), Situation::BadFunctionCall);
    number("copy(4)", 5);
}

TEST_F(Runtime, BodyComparisonUsesNestedArgumentTokensWithoutExecution)
{
    ASSERT_EQ(run("ifn f(){return missing(1);}"), Situation::Success);
    ASSERT_EQ(run("ifn g(arg){ return missing( 1 ); }"), Situation::Success);
    ASSERT_EQ(run("ifn h(){return missing(2);}"), Situation::Success);
    number("f==g", 1);
    number("g!=h", 1);
    number("f==h", 0);
}

TEST_F(Runtime, SelectedTargetSurvivesRebindingInArgument)
{
    ASSERT_EQ(run("ifn f(x){return 10+x;}"), Situation::Success);
    number("f(f=2)", 12);
    number("f", 2);
}

TEST_F(Runtime, EachCallRunsOnceBeforeOrdinaryOperandsOnEveryEvaluation)
{
    ASSERT_EQ(run("let x=0;"), Situation::Success);
    ASSERT_EQ(run("ifn step(){x+=1;return x;}"), Situation::Success);
    Expression e;
    ASSERT_EQ(evaluate("x+step()", e), Situation::Success);
    EXPECT_FLOAT_EQ(getValueType(e.v, 1).Num().getFloatValue(), 2);
    ASSERT_EQ(e.calculate(), Situation::Success);
    EXPECT_FLOAT_EQ(getValueType(e.v, 1).Num().getFloatValue(), 4);
    number("step()-step()", -1);
    number("0&&step()", 0);
    number("x", 5);
    ASSERT_EQ(run("while step()<7:{}"), Situation::Success);
    number("x", 7);
}

TEST_F(Runtime, ArgumentFailuresSkipBodyAndPreserveCaller)
{
    ASSERT_EQ(run("let calls=0;"), Situation::Success);
    ASSERT_EQ(run("ifn add(a,b){calls+=1;return a+b;}"), Situation::Success);
    EXPECT_EQ(run("add(1);"), Situation::BadArgument);
    EXPECT_EQ(run("add(missing,1);"), Situation::VariableNotFound);
    number("calls", 0);
    number("1+add(2,add(4,8))*5", 71);
    number("calls", 2);
}

TEST_F(Runtime, ReturnEscapesLoopsAndEmptyReturnsAreZero)
{
    ASSERT_EQ(run("ifn find(n){while n>0:{if n==2:{let result=n*4;return result;}n-=1;}return;}"), Situation::Success);
    ASSERT_EQ(run("ifn empty(){}"), Situation::Success);
    number("find(4)", 8);
    number("find(1)", 0);
    number("empty()", 0);
    EXPECT_EQ(Variable::variables.size(), 2u);
}

TEST_F(Runtime, LocalReferenceEscapeIsRejectedEvenInsideContainers)
{
    ASSERT_EQ(run("ifn bad(){let a[1];borrow a[0],r;return r;}"), Situation::Success);
    ASSERT_EQ(run("ifn nested(){let a[1];let x;borrow x,r;a[0]=r;return a;}"), Situation::Success);
    EXPECT_EQ(run("bad();"), Situation::BadArgument);
    EXPECT_EQ(run("nested();"), Situation::BadArgument);
    EXPECT_EQ(Variable::variables.size(), 2u);
}

TEST_F(Runtime, CallerReferenceSurvivesReturn)
{
    ASSERT_EQ(run("let x=1;"), Situation::Success);
    ASSERT_EQ(run("borrow x,r;"), Situation::Success);
    ASSERT_EQ(run("ifn id(a) return a;"), Situation::Success);
    ASSERT_EQ(run("let alias=id(r);"), Situation::Success);
    ASSERT_EQ(run("x=12;"), Situation::Success);
    number("alias", 12);
}

TEST_F(Runtime, ErrorsAndLoopSignalsStopAtCallBoundary)
{
    ASSERT_EQ(run("ifn bad(){let x=2;return missing;}"), Situation::Success);
    ASSERT_EQ(run("ifn jump(){break;}"), Situation::Success);
    EXPECT_EQ(run("bad();"), Situation::VariableNotFound);
    EXPECT_EQ(run("bad();"), Situation::VariableNotFound);
    EXPECT_EQ(run("while 1:jump();"), Situation::BadStatement);
    EXPECT_TRUE(Variable::frames.empty());
    EXPECT_EQ(Variable::variables.size(), 2u);
}

TEST_F(Runtime, FunctionStorageRestrictions)
{
    ASSERT_EQ(run("ifn f(){}"), Situation::Success);
    ASSERT_EQ(run("let arr[1];"), Situation::Success);
    ASSERT_EQ(run("ifn factory(){return f;}"), Situation::Success);
    EXPECT_EQ(run("arr[0]=f;"), Situation::NotAssigner);
    EXPECT_EQ(run("factory();"), Situation::BadArgument);
    EXPECT_EQ(run("let x=(f);"), Situation::NotAssigner);
}

TEST_F(Runtime, CyclicTargetFailsWithoutEnteringArgument)
{
    ASSERT_EQ(run("let x=1;"), Situation::Success);
    ASSERT_EQ(run("borrow x,r;"), Situation::Success);
    ASSERT_EQ(run("x=r;"), Situation::Success);
    EXPECT_EQ(run("r(missing);"), Situation::BadFunctionCall);
}
} // namespace Oblivia::Tests
