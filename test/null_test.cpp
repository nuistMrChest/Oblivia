// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "runtime_test.h"

namespace Oblivia::Tests
{
TEST(NullStorage, DefaultPayloadAndSlotMetadataAgree)
{
    ValueType detached;
    EXPECT_TRUE(std::holds_alternative<std::monostate>(detached.v));
    Variable variable;
    ArrayElement element;
    Attribute field;
    for (auto slot : {&variable.as, &element.as, &field.as})
    {
        ASSERT_NE(slot->holderType, nullptr);
        ASSERT_NE(slot->holderCal, nullptr);
        EXPECT_EQ(*slot->holderType, Type::Null);
        EXPECT_FALSE(*slot->holderCal);
        EXPECT_TRUE(std::holds_alternative<std::monostate>(slot->v));
    }
}

struct NullCase
{
    const char *name;
    std::vector<std::string> setup;
    std::string expression;
};

void PrintTo(const NullCase &source, std::ostream *out)
{
    *out << source.expression;
}

class NullSource : public Runtime, public testing::WithParamInterface<NullCase>
{
};

TEST_P(NullSource, HasNullTypeAndSurvivesCopy)
{
    const auto &source = GetParam();
    for (const auto &statement : source.setup)
        ASSERT_EQ(run(statement), Situation::Success) << statement;

    Expression expr;
    ASSERT_EQ(evaluate(source.expression, expr), Situation::Success);
    EXPECT_EQ(getTrueType(expr.v, 1), Type::Null);
    EXPECT_TRUE(std::holds_alternative<std::monostate>(getTrueValueType(expr.v, 1).v));

    ASSERT_EQ(run("let saved=" + source.expression + ";"), Situation::Success);
    number("saved==null", 1);
    number("saved==0", 0);
    std::ostringstream output;
    Redirect capture(std::cout, output.rdbuf());
    ASSERT_EQ(run("print saved;"), Situation::Success);
    EXPECT_EQ(output.str(), "null");
}

INSTANTIATE_TEST_SUITE_P(
    Origins, NullSource,
    testing::Values(NullCase{"Literal", {}, "null"},
                    NullCase{"Variable", {"let x;"}, "x"},
                    NullCase{"Array", {"let a[3];", "a[0]=0;"}, "a[2]"},
                    NullCase{"HashArray", {"let a # 2;"}, "a#1"},
                    NullCase{"AddedField", {"let obj@;", "obj+=key;"}, "obj->key"},
                    NullCase{"ObjectCopy", {"let obj@;", "let copy=obj+key;"}, "copy->key"},
                    NullCase{"MovedSource", {"let x=0;", "let dest;", "move x,dest;"}, "x"},
                    NullCase{"BareReturn", {"ifn f(){return;return 1;}"}, "f()"},
                    NullCase{"EmptyBody", {"ifn empty(){}"}, "empty()"},
                    NullCase{"Fallthrough", {"ifn f(){let x=42;}"}, "f()"},
                    NullCase{"ExplicitReturn", {"ifn f(){return null;}"}, "f()"}),
    [](const testing::TestParamInfo<NullCase> &info) { return info.param.name; });

class NullRuntime : public Runtime
{
};

TEST_F(NullRuntime, FailedArithmeticPreservesNullAndAssignmentRestoresNumbers)
{
    ASSERT_EQ(run("let x;"), Situation::Success);
    EXPECT_EQ(run("x+=1;"), Situation::NotCalcutalable);
    EXPECT_EQ(run("if x:x=1;"), Situation::NotBoolean);
    number("x==null", 1);
    ASSERT_EQ(run("x=0;"), Situation::Success);
    ASSERT_EQ(run("x+=2;"), Situation::Success);
    number("x", 2);
    ASSERT_EQ(run("x=null;"), Situation::Success);
    EXPECT_EQ(run("x*=2;"), Situation::NotCalcutalable);
    number("x==null", 1);
}

TEST_F(NullRuntime, ExplicitZeroReturnIsNumericAndOnlyZeroIsFalse)
{
    ASSERT_EQ(run("ifn zero(){return 0;}"), Situation::Success);
    number("zero()", 0);
    number("zero()==null", 0);
    ASSERT_EQ(run("let hits=0;"), Situation::Success);
    ASSERT_EQ(run("if zero():hits+=1;"), Situation::Success);
    ASSERT_EQ(run("if 2:hits+=2;"), Situation::Success);
    ASSERT_EQ(run("if 0-3:hits+=4;"), Situation::Success);
    number("hits", 6);
}

TEST_F(NullRuntime, MovePreservesContainerAndExistingBorrowsTrackSource)
{
    ASSERT_EQ(run("let src[2];"), Situation::Success);
    ASSERT_EQ(run("src[0]=0;"), Situation::Success);
    ASSERT_EQ(run("borrow src,r;"), Situation::Success);
    ASSERT_EQ(run("let dest=9;"), Situation::Success);
    ASSERT_EQ(run("move src,dest;"), Situation::Success);
    number("dest[0]", 0);
    number("dest[1]==null", 1);
    number("r==null", 1);
    ASSERT_EQ(run("src=7;"), Situation::Success);
    number("r", 7);
    number("dest[0]", 0);
}
} // namespace Oblivia::Tests
