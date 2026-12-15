// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include "interpreter.h"
#include "runtime_test.h"

namespace Oblivia::Tests
{
TEST_F(Runtime, FileEntryRunsBlockAndReleasesBindings)
{
    std::ostringstream output;
    Redirect redirect(std::cout, output.rdbuf());
    interpreter(TEST_DATA_DIR "/program.obl");
    EXPECT_EQ(output.str(), "42\n");
    EXPECT_TRUE(Variable::variables.empty());
}

TEST_F(Runtime, FileEntryReportsMissingFile)
{
    std::ostringstream output;
    Redirect redirect(std::cout, output.rdbuf());
    interpreter(TEST_DATA_DIR "/absent.obl");
    EXPECT_EQ(output.str(), "Path not found\n");
}

TEST_F(Runtime, FileEntryRequiresOneStatementUnlikeInclude)
{
    std::ostringstream output;
    Redirect redirect(std::cout, output.rdbuf());
    interpreter(TEST_DATA_DIR "/library.inc");
    EXPECT_EQ(output.str(), "Ilegal Statement\n");
    EXPECT_TRUE(Variable::variables.empty());
}

TEST(Diagnostics, StreamStatusAndTypeNames)
{
    std::ostringstream output;
    output << Situation::BadArgument << ' ' << Type::Null << ' ' << StatementType::OFn << ' ' << TokenType::NullLiteral;
    EXPECT_EQ(output.str(), "BadArgument Null OFn NullLiteral");
}
} // namespace Oblivia::Tests
