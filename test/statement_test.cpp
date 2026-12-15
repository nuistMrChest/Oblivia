// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "repl.h"
#include "runtime_test.h"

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
                                         "return 1 2;"));

TEST_F(Runtime, InvalidInitializerLeavesNameAvailable)
{
    EXPECT_EQ(run("let value=missing;"), Situation::VariableNotFound);
    EXPECT_EQ(Variable::find("value", 1), nullptr);
    ASSERT_EQ(run("let value;"), Situation::Success);
    EXPECT_EQ(run("let value=1;"), Situation::UsedIdentifier);
    number("value", 0);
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
    ASSERT_EQ(run("move r,b->field;"), Situation::Success);
    number("b->field", 42);
    number("a[0]", 0);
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
