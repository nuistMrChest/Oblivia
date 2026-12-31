// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "repl.h"
#include "runtime_test.h"
#include <chrono>
#include <filesystem>
#include <fstream>

namespace Oblivia::Tests
{
class MalformedStatement : public testing::TestWithParam<const char *>
{
};
TEST_P(MalformedStatement, RejectedBeforeExecution)
{
    Tokens t;
    ASSERT_EQ(lex(GetParam(), t), Situation::Success);
    EXPECT_FALSE(isStatement(t)) << GetParam();
}
INSTANTIATE_TEST_SUITE_P(Parser, MalformedStatement,
                         testing::Values("", "let;", "let x=;", "print;", "scan;", "borrow x;", "move x;",
                                         "if 1 print 1;", "while :{}", "{let x;} print x;", "ifn f(x,x){}",
                                         "ifn f(x,){}", "ifn f(,a){}", "ofn f;", "ofn f program;", "ofn f \"prog\" 1;",
                                         "return 1 2;", "print to x;", "print x to;", "print x to append;",
                                         "print x append;", "scan x from;", "scan x from y append;", "print x from y;",
                                         "scan x to y;", "let to;", "let from;", "let append;"));

TEST_F(Runtime, InvalidInitializerLeavesNameAvailable)
{
    EXPECT_EQ(run("let value=missing;"), Situation::VariableNotFound);
    EXPECT_EQ(Variable::find("value", 1), nullptr);
    ASSERT_EQ(run("let value;"), Situation::Success);
    EXPECT_EQ(run("let value=1;"), Situation::UsedIdentifier);
    number("value==null", 1);
    number("value==0", 0);
}

TEST_F(Runtime, BranchesAndLoopControlLeaveNoLocals)
{
    ASSERT_EQ(run("let sum=0;"), Situation::Success);
    ASSERT_EQ(run("{let i=0;while 1:{i+=1;if i==2:continue;if i>4:break;if i==1:sum+=10;else sum+=i;}}"),
              Situation::Success);
    number("sum", 17);
    EXPECT_EQ(Variable::find("i", 10), nullptr);
    EXPECT_EQ(run("{else print 1;}"), Situation::UnlinkedElse);
}

TEST_F(Runtime, FailureUnwindsNestedScopes)
{
    ASSERT_EQ(run("let x=1;"), Situation::Success);
    EXPECT_EQ(run("{let x=2;while 1:{let y=3;if y:return 1;}}"), Situation::BadStatement);
    EXPECT_EQ(Variable::variables.size(), 1u);
    number("x", 1);
}

TEST_F(Runtime, NullConditionsAreRejected)
{
    EXPECT_EQ(run("if null:print 1;"), Situation::NotBoolean);
    EXPECT_EQ(run("while null:{}"), Situation::NotBoolean);
}

TEST_F(Runtime, MoveTransfersReferentAndResetsSource)
{
    ASSERT_EQ(run("let a[1];"), Situation::Success);
    ASSERT_EQ(run("a[0]=42;"), Situation::Success);
    ASSERT_EQ(run("borrow a[0],r;"), Situation::Success);
    ASSERT_EQ(run("let b@;"), Situation::Success);
    ASSERT_EQ(run("b+=field;"), Situation::Success);
    number("b->field==null", 1);
    ASSERT_EQ(run("move r,b->field;"), Situation::Success);
    number("b->field", 42);
    number("a[0]==null", 1);
    number("r==null", 1);
}

TEST_F(Runtime, RejectsOverlappingMoveAndBorrowOfLiteral)
{
    ASSERT_EQ(run("let a[1];"), Situation::Success);
    EXPECT_EQ(run("move a,a[0];"), Situation::NotMovable);
    EXPECT_EQ(run("borrow 3,tmp;"), Situation::NotOwner);
}

TEST_F(Runtime, ExecuteUsesNestedScopeAndIncludeSharesScope)
{
    ASSERT_EQ(run("include \"" TEST_DATA_DIR "/library.inc\";"), Situation::Success);
    number("plus(3)", 10);
    ASSERT_EQ(run(R"(execute "{let local=2;base+=local;}";)"), Situation::Success);
    number("base", 9);
    EXPECT_EQ(Variable::find("local", 2), nullptr);
    EXPECT_EQ(run("include \"" TEST_DATA_DIR "/missing.inc\";"), Situation::BadPath);
    EXPECT_EQ(run("execute 1;"), Situation::NotString);
}

TEST_F(Runtime, FileStatementsPreserveContentsAndReportFailures)
{
    namespace fs = std::filesystem;
    const auto dir = "oblivia_io_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
    ASSERT_TRUE(fs::create_directory(dir));
    struct Cleanup
    {
        fs::path dir;
        ~Cleanup()
        {
            std::error_code error;
            fs::remove_all(dir, error);
        }
    } cleanup{dir};

    ASSERT_EQ(run("let dir=\"" + dir + "/\";"), Situation::Success);
    ASSERT_EQ(run(R"(let path=dir+"notes";)"), Situation::Success);
    ASSERT_EQ(run("let data=7;"), Situation::Success);
    EXPECT_EQ(run("scan data from path;"), Situation::BadPath);
    EXPECT_EQ(run("scan data from 42;"), Situation::NotString);
    EXPECT_EQ(run("print data to null;"), Situation::NotString);
    EXPECT_EQ(run("print data to dir;"), Situation::BadPath);
    EXPECT_EQ(run("scan 1 from path;"), Situation::NotAssignable);
    number("data", 7);

    ASSERT_EQ(run(R"(print "discard" to path append;)"), Situation::Success);
    ASSERT_EQ(run(R"(print "to" to (dir+"notes");)"), Situation::Success);
    ASSERT_EQ(run(R"(print "from\r\nappend\n" to path append;)"), Situation::Success);
    ASSERT_EQ(run("print data to path append;"), Situation::Success);
    ASSERT_EQ(run("ifn filename(){return path;}"), Situation::Success);
    ASSERT_EQ(run("scan data from filename();"), Situation::Success);
    number(R"(data=="tofrom\r\nappend\n7")", 1);

    ASSERT_EQ(run(R"(print "" to path;)"), Situation::Success);
    ASSERT_EQ(run("scan data from path;"), Situation::Success);
    number(R"(data=="")", 1);

    const std::string bytes = std::string(8192, 'x') + std::string("\0\r\n", 3);
    std::ofstream(dir + "/notes", std::ios::binary) << bytes;
    ASSERT_EQ(run("let items[1];"), Situation::Success);
    ASSERT_EQ(run("scan items[0] from path;"), Situation::Success);
    Expression value;
    ASSERT_EQ(evaluate("items[0]", value), Situation::Success);
    ASSERT_EQ(getTrueType(value.v, 1), Type::String);
    EXPECT_EQ(getString(value.v, 1).getCont(), bytes);
}

TEST_F(Runtime, ScanPreservesSpacesAndPrintAddsNoNewline)
{
    std::istringstream input("Ada 007\n");
    std::ostringstream output;
    Redirect in(std::cin, input.rdbuf()), out(std::cout, output.rdbuf());
    ASSERT_EQ(run("let a[1];"), Situation::Success);
    ASSERT_EQ(run("scan a[0];"), Situation::Success);
    ASSERT_EQ(run("print a[0];"), Situation::Success);
    EXPECT_EQ(output.str(), "Ada 007");
}

TEST_F(Runtime, ReplRecoversAndRestoresScope)
{
    std::istringstream input("let x=5;\n/scope_up\nlet x=8;\nprint x;\n/scope_down\nnull();\nprint x;\n/exit\n");
    std::ostringstream output;
    Redirect in(std::cin, input.rdbuf()), out(std::cout, output.rdbuf());
    REPL();
    EXPECT_NE(output.str().find("8Success"), std::string::npos);
    EXPECT_NE(output.str().find("BadFunctionCall"), std::string::npos);
    EXPECT_NE(output.str().find("5Success"), std::string::npos);
    EXPECT_EQ(Variable::variables.size(), 1u);
}
} // namespace Oblivia::Tests
