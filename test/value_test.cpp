// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "runtime_test.h"
#include <cmath>
#include <limits>

namespace Oblivia::Tests
{
TEST(Numbers, DecimalDivisionAndSignedRemainder)
{
    const Number n("7.5");
    EXPECT_FLOAT_EQ((n / Number(3)).getFloatValue(), 2.5f);
    EXPECT_FLOAT_EQ((Number(-7) % Number(3)).getFloatValue(), -1);
    EXPECT_EQ(n.getSizeT(), 7u);
    EXPECT_FALSE(static_cast<bool>(Number(std::numeric_limits<float>::quiet_NaN())));
    EXPECT_TRUE(static_cast<bool>(Number(-1)));
}

TEST(Numbers, CompoundOperationsMutateAndReturnSelf)
{
    Number n(7);
    EXPECT_EQ(&(n += Number(2)), &n);
    n -= Number(1);
    n *= Number(3);
    n /= Number(2);
    n %= Number(5);
    EXPECT_FLOAT_EQ(n.getFloatValue(), 2);
}

TEST(Numbers, ExactIntegersAndPromotion)
{
    const Number max("18446744073709551615.0");
    std::ostringstream out;
    out << max << " " << (Number(0) - max);
    EXPECT_EQ(out.str(), "18446744073709551615 -18446744073709551615");
    EXPECT_TRUE(max - Number("18446744073709551614") == Number(1));
    EXPECT_TRUE(max % Number(10) == Number(5));
    EXPECT_TRUE(max / Number(3) == Number(6148914691236517205ULL));
    EXPECT_TRUE(max + Number(1) > max);
    EXPECT_TRUE(max * Number(2) > max);
    EXPECT_TRUE(Number(1.5L) + Number(1.5L) == Number(3));
    EXPECT_TRUE(Number(-3) < Number(-2.5L));
    EXPECT_TRUE(Number(-2.5L) < Number(-2));
    EXPECT_FALSE(Number(-1e-50L).validIndex(10));
    EXPECT_TRUE(Number(9.99L).validIndex(10));
}

TEST(Numbers, ReservedMagnitudeAndSpecialValues)
{
    constexpr auto limit = std::numeric_limits<long double>::max();
    const Number finite(std::nextafter(limit, 0.L));
    const Number inf = Number(1) / Number(0);
    EXPECT_TRUE(finite < inf);
    EXPECT_TRUE(Number(limit) == inf);
    EXPECT_TRUE(Number(-limit) == Number(-1) / Number(0));
    EXPECT_TRUE(finite * Number(2) == inf);
    EXPECT_TRUE(finite * Number(-2) == Number(-limit));
    EXPECT_FALSE(inf.validIndex(10));
    const Number nan = inf - inf;
    EXPECT_FALSE(bool(nan));
    EXPECT_FALSE(nan == nan);
    EXPECT_FALSE(nan <= inf);
    EXPECT_FALSE(nan.validIndex(10));
}

TEST(Strings, ConcatenationKeepsInputsAndIndexReturnsOneByte)
{
    String a("ab"), b("cd");
    auto joined = a + b;
    EXPECT_EQ(joined.getCont(), "abcd");
    EXPECT_EQ(a.getCont(), "ab");
    EXPECT_EQ(joined.visitValue(2).getCont(), "c");
}

TEST(Containers, ArrayCopyOwnsIndependentNestedObject)
{
    Array a(2);
    auto &slot = a.visitValue(0).as;
    slot.v = std::make_unique<Object>();
    slot.sync();
    slot.Obj().addAttribute("key", Number(7));
    Array copy(a);
    EXPECT_TRUE(static_cast<bool>(copy == a));
    copy.visitValue(0).as.Obj().visitAttribute("key").as.Num() = Number(2);
    EXPECT_FALSE(static_cast<bool>(copy == a));
    EXPECT_FLOAT_EQ(slot.Obj().visitAttribute("key").as.Num().getFloatValue(), 7);
    EXPECT_FLOAT_EQ(a.visitValue(1).as.Num().getFloatValue(), 0);
}

TEST(Containers, ObjectAssignmentPreservesNullAndFieldIndex)
{
    Object source;
    source.addAttribute("key");
    auto &slot = source.visitAttribute("key").as;
    slot.v = std::monostate{};
    slot.sync();
    Object copy;
    copy = source;
    ASSERT_TRUE(copy.attributeExist("key"));
    EXPECT_EQ(copy.visitAttribute("key").type, Type::Null);
    EXPECT_FALSE(copy.visitAttribute("key").calculatable);
    EXPECT_TRUE(static_cast<bool>(copy == source));
}

TEST(References, RebindingRemovesOldRegistrationAndCopiesAreIndependent)
{
    Variable a, b;
    {
        Reference first(a.as, &a.type);
        Reference second(first);
        EXPECT_EQ(a.as.refed_by.size(), 2u);
        second = Reference(b.as, &b.type);
        EXPECT_EQ(a.as.refed_by.size(), 1u);
        ASSERT_EQ(b.as.refed_by.size(), 1u);
        EXPECT_EQ(b.as.refed_by.front(), &second);
        second = second;
        EXPECT_EQ(b.as.refed_by.size(), 1u);
    }
    EXPECT_TRUE(a.as.refed_by.empty());
    EXPECT_TRUE(b.as.refed_by.empty());
}

TEST(References, DestructionNullsAllDirectOwnersButPreservesNextLink)
{
    Variable holder, other, indirect;
    Array array(1);
    Object object;
    object.addAttribute("key");
    auto &item = array.visitValue(0);
    auto &field = object.visitAttribute("key");
    {
        Variable target;
        holder.as.v = std::make_unique<Reference>(target.as, &target.type);
        holder.as.sync();
        other.as = holder.as;
        item.as = holder.as;
        field.as = holder.as;
        indirect.as.v = std::make_unique<Reference>(holder.as, &holder.type);
        indirect.as.sync();
        EXPECT_EQ(target.as.refed_by.size(), 4u);
        EXPECT_EQ(resolve(&indirect.as), &target.as);
    }
    for (auto *value : {&holder.as, &other.as, &item.as, &field.as})
    {
        EXPECT_EQ(*value->holderType, Type::Null);
        EXPECT_FALSE(*value->holderCal);
        EXPECT_TRUE(std::holds_alternative<std::monostate>(value->v));
    }
    EXPECT_EQ(indirect.type, Type::Reference);
    holder.as.v = Number(8);
    holder.as.sync();
    EXPECT_EQ(resolve(&indirect.as), &holder.as);
    EXPECT_TRUE(holder.calculatable);
}

TEST(References, CycleHasNoTerminalValue)
{
    Variable a, b;
    a.as.v = std::make_unique<Reference>(b.as, &b.type);
    a.as.sync();
    b.as.v = std::make_unique<Reference>(a.as, &a.type);
    b.as.sync();
    EXPECT_EQ(resolve(&a.as), nullptr);
    EXPECT_EQ(resolve(&b.as), nullptr);
}

TEST_F(Runtime, GuardRestoresShadowedNameAndErasesDeeperLevels)
{
    auto outer = new Variable(1, "x", Number(1));
    {
        ScopeGuard guard(2);
        auto inner = new Variable(2, "x", Number(2));
        new Variable(3, "y");
        EXPECT_EQ(Variable::find("x", 3), inner);
        EXPECT_EQ(Variable::find("x", 1), outer);
    }
    EXPECT_EQ(Variable::find("x", 3), outer);
    EXPECT_EQ(Variable::find("y", 3), nullptr);
    EXPECT_EQ(Variable::variables.size(), 1u);
}
} // namespace Oblivia::Tests
