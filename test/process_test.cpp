// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "Process/process.h"
#include "runtime_test.h"

namespace Oblivia::Tests
{
TEST(Process, PreservesEmptySpacesQuotesAndTrailingBackslash)
{
    ProcessResult result;
    ASSERT_EQ(runProcess(PROCESS_FIXTURE, {"args", "", "a b", "a\"b", "tail\\", "x\\\"y"}, "", result),
              Situation::Success);
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_EQ(result.output, "\na b\na\"b\ntail\\\nx\\\"y\n");
}

TEST(Process, ReadsBothStreamsBeforeChildConsumesLargeInput)
{
    ProcessResult result;
    std::string input(200000, 'i');
    input[100] = '\0';
    ASSERT_EQ(runProcess(PROCESS_FIXTURE, {"large"}, input, result), Situation::Success);
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_TRUE(result.output == std::string(200000, 'o') + input);
    EXPECT_TRUE(result.error == std::string(200000, 'e'));
}

TEST(Process, NonzeroExitStillCapturesBothStreams)
{
    ProcessResult result;
    ASSERT_EQ(runProcess(PROCESS_FIXTURE, {"fail"}, "", result), Situation::Success);
    EXPECT_EQ(result.exitCode, 7);
    EXPECT_EQ(result.output, "discard");
    EXPECT_EQ(result.error, "diagnostic");
}

TEST(Process, MissingProgramProvidesDiagnostic)
{
    ProcessResult result;
    EXPECT_EQ(runProcess(PROCESS_FIXTURE ".missing", {}, "", result), Situation::BadFunctionCall);
    EXPECT_FALSE(result.diagnostic.empty());
}

TEST(Process, EarlyCloseDoesNotKillParentOrBreakNextCall)
{
    ProcessResult broken, next;
    EXPECT_EQ(runProcess(PROCESS_FIXTURE, {"close"}, std::string(4194304, 'a'), broken), Situation::BadFunctionCall);
    ASSERT_EQ(runProcess(PROCESS_FIXTURE, {"echo"}, "next", next), Situation::Success);
    EXPECT_EQ(next.output, "next");
}

TEST_F(Runtime, ExternalLinesAndErrorArray)
{
    ASSERT_EQ(run("ofn lines \"" PROCESS_FIXTURE "\" \"lines\";"), Situation::Success);
    ASSERT_EQ(run("ofn fail \"" PROCESS_FIXTURE "\" \"fail\";"), Situation::Success);
    ASSERT_EQ(run("let a=lines();"), Situation::Success);
    auto a = Variable::find("a", 1);
    ASSERT_NE(a, nullptr);
    ASSERT_EQ(a->type, Type::Array);
    ASSERT_EQ(a->as.Arr().getLength(), 3);
    number(R"(a[0]=="a")", 1);
    number(R"(a[1]=="")", 1);
    number(R"(a[2]=="b")", 1);
    ASSERT_EQ(run("let e=fail();"), Situation::Success);
    number("e[0]==null", 1);
    number(R"(e[1]=="diagnostic")", 1);
}

TEST_F(Runtime, ExternalInputBoundariesAndReferenceCalls)
{
    ASSERT_EQ(run("ofn echo \"" PROCESS_FIXTURE "\" \"echo\";"), Situation::Success);
    ASSERT_EQ(run("let copy=echo;"), Situation::Success);
    ASSERT_EQ(run("borrow echo,r;"), Situation::Success);
    ASSERT_EQ(run("let empty=copy();"), Situation::Success);
    auto empty = Variable::find("empty", 1);
    ASSERT_NE(empty, nullptr);
    ASSERT_EQ(empty->type, Type::Array);
    EXPECT_EQ(empty->as.Arr().getLength(), 0);
    number("copy==echo", 1);
    number(R"(r("")[0]=="")", 1);
    number(R"(echo(12,"x")[0]=="12")", 1);
    EXPECT_EQ(run("echo(null);"), Situation::BadArgument);
    EXPECT_EQ(run(R"(echo("x\ny");)"), Situation::BadArgument);
    EXPECT_EQ(run("echo(empty);"), Situation::BadArgument);
}
} // namespace Oblivia::Tests
