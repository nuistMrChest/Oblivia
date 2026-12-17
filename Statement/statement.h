// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Statement validation, construction and control flow.
#ifndef STATEMENT_H
#define STATEMENT_H

#include "../Expression/expression.h"
#include "../Situation/situation.h"
#include "../Tokenize/tokenize.h"
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace Oblivia
{
/// Control signal propagated separately from execution errors.
enum class ExecuteResult
{
    Other, ///< Continue with the next statement.

    EndLoop,      ///< Leave the nearest loop.
    ContinueLoop, ///< Start the next loop iteration.

    Return ///< Propagate the return expression to the calling function.
};

/// Dispatch tag selected from the leading token of a statement.
enum class StatementType
{
    Null,
    Expr,
    Let,
    Print,
    Scan,
    If,
    Else,
    While,
    Block,
    IFn,
    OFn,
    Break,
    Continue,
    Execute,
    Borrow,
    Move,
    Include,
    Return
};

/// Select a statement kind from its first token. Empty input yields StatementType::Null.
StatementType getStateType(const Tokens &a);

/// Write the printable representation to os and return the stream.
std::ostream &operator<<(std::ostream &os, const StatementType &a);

/// Check whether t forms one complete statement without executing it.
bool isStatement(const Tokens &t);

/// Base node for a statement at a specific dynamic scope level.
class Statement
{
  public:
    /// Source tokens retained for building and diagnostics.
    Tokens tokens;
    /// Current type or dispatch tag.
    StatementType type;
    /// Dynamic scope level for name lookup.
    size_t scope_level;

    /// Linked alternate branch, if present.
    Statement *e;

    /// Whether this alternative is paired with a conditional.
    bool linked;

    /// Whether the conditional has an alternate branch.
    bool have_else;

    /// Create a default Statement instance.
    Statement();
    /// Execute a built statement in its assigned scope.
    /// @param[out] ret Return expression when a function exits.
    /// @param[out] result Control signal for the enclosing block, loop or function.
    /// @param included Keep top-level declarations of an included block alive.
    /// @return Interpreter status, independent of the control signal.
    virtual Situation execute(Expression &ret, ExecuteResult &result, bool included = false) = 0;
    /// Prepare the statement for execution from its stored tokens.
    virtual Situation build() = 0;
    /// Write the statement tokens to os and return the stream.
    friend std::ostream &operator<<(std::ostream &os, const Statement &a);

    /// Release the concrete object through its base interface.
    virtual ~Statement() = default;
};

/// Construct a statement after syntax validation.
/// @param[out] r Owning pointer to the constructed node on success.
/// @param l Scope level for name lookup during execution.
/// @param t Tokens accepted by isStatement().
/// @return Construction status, including branch-linking failures.
Situation buildStatement(std::unique_ptr<Statement> &r, size_t l, const Tokens &t);

/// Evaluate an expression for its side effects and discard its value.
class Expr : public Statement
{
  private:
    Expression e;

  public:
    /// Create a default Expr instance.
    Expr();
    /// Initialize the node with statement tokens t at level l.
    Expr(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of an expression statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Declare a name after its initializer has evaluated successfully.
class Let : public Statement
{
  public:
    /// Binding or field name.
    std::string name;
    /// Initializer or requested array length.
    Expression val;
    /// Initialization mode selected by the declaration syntax.
    Type val_ty;
    /// Create a default Let instance.
    Let();
    /// Initialize the node with statement tokens t at level l.
    Let(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of a let statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Write a value to stdout or a file without an implicit newline.
class Print : public Statement
{
  private:
    Expression e;                   ///< Value to format before evaluating the path.
    std::optional<Expression> path; ///< String expression after to, absent for stdout.
    bool append = false;            ///< Append instead of truncating an existing file.

  public:
    /// Create a default Print instance.
    Print();
    /// Initialize the node with statement tokens t at level l.
    Print(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Accept `print value;` or `print value to path [append];`.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Assign one stdin line or the entire contents of a file as a string.
class Scan : public Statement
{
  private:
    Expression target;              ///< Writable destination evaluated on each execution.
    std::optional<Expression> path; ///< String expression after from, absent for stdin.

  public:
    /// Create a default Scan instance.
    Scan();
    /// Initialize the node with statement tokens t at level l.
    Scan(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Accept `scan target;` or `scan target from path;`.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Execute a sequence in a child scope and link sibling branches.
class Block : public Statement
{
  private:
    Situation linkElse();

  public:
    /// Owned children in source order.
    std::vector<std::unique_ptr<Statement>> subStates;

    /// Create a default Block instance.
    Block();
    /// Initialize the node with statement tokens t at level l.
    Block(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of a block statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

class Else;

/// Evaluate a numeric condition and dispatch the selected branch.
class If : public Statement
{
  public:
    /// Condition evaluated before entering the body.
    Expression j;
    /// Statement selected when the condition is true.
    std::unique_ptr<Statement> t;

    /// Create a default If instance.
    If();
    /// Initialize the node with statement tokens t at level l.
    If(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of an if statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Alternative branch linked to an unmatched if in the same block.
class Else : public Statement
{
  public:
    /// Statement selected when the condition is false.
    std::unique_ptr<Statement> f;

    /// Create a default Else instance.
    Else();
    /// Initialize the node with statement tokens t at level l.
    Else(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of an else statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Repeat a statement while its condition is true, consuming loop control signals.
class While : public Statement
{
  public:
    /// Loop body.
    std::unique_ptr<Statement> d;
    /// Condition evaluated before entering the body.
    Expression j;
    /// Create a default While instance.
    While();
    /// Initialize the node with statement tokens t at level l.
    While(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of a while statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Signal termination of the nearest enclosing loop.
class Break : public Statement
{
  public:
    /// Create a default Break instance.
    Break();
    /// Initialize the node with statement tokens t at level l.
    Break(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of a break statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Signal that the nearest loop should recheck its condition.
class Continue : public Statement
{
  public:
    /// Create a default Continue instance.
    Continue();
    /// Initialize the node with statement tokens t at level l.
    Continue(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of a continue statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Parse and execute a string as one statement in a nested scope.
class Execute : public Statement
{
  public:
    /// Evaluated source text.
    std::string code;
    /// Create a default Execute instance.
    Execute();
    /// Initialize the node with statement tokens t at level l.
    Execute(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of an execute statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Check whether a token names persistent, assignable storage at level l.
bool isOwner(const Token &a, size_t l);

/// Transfer a value between resolved locations and reset the source to zero.
class Move : public Statement
{
  public:
    /// Expression selecting the source location.
    Expression from;
    /// Expression selecting the destination location.
    Expression to;
    /// Create a default Move instance.
    Move();
    /// Initialize the node with statement tokens t at level l.
    Move(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of a move statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Bind a new name to an existing storage location without copying its value.
class Borrow : public Statement
{
  public:
    /// Binding or field name.
    std::string name;
    /// Expression selecting the source location.
    Expression from;
    /// Create a default Borrow instance.
    Borrow();
    /// Initialize the node with statement tokens t at level l.
    Borrow(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of a borrow statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Load statements from a file into the current scope.
class Include : public Statement
{
  public:
    /// Expression producing the included file path.
    Expression pe;
    /// Create a default Include instance.
    Include();
    /// Initialize the node with statement tokens t at level l.
    Include(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of an include statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Bind a parameter list and read-only body to an internal function name.
class IFn : public Statement
{
  public:
    /// Binding or field name.
    std::string name;
    /// Distinct formal names in declaration order.
    std::vector<std::string> arguments;
    /// Shared immutable function definition.
    std::shared_ptr<const Statement> body;
    /// Create a default IFn instance.
    IFn();
    /// Initialize the node with statement tokens t at level l.
    IFn(size_t l, const Tokens &t);

    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of an internal declaration, including parameter uniqueness.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

/// Bind a program and fixed arguments without launching it.
class OFn : public Statement
{
  public:
    /// Initialize the node with statement tokens t at level l.
    OFn(size_t l, const Tokens &t);
    /// Check the syntax of a declaration with literal program and startup arguments.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build() override;
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false) override;
};
/// Snapshot a return value before cleanup, rejecting references to expiring locals.
class Return : public Statement
{
  public:
    /// Optional expression evaluated before returning.
    Expression ret_val;
    /// Create a default Return instance.
    Return();
    /// Initialize the node with statement tokens t at level l.
    Return(size_t l, const Tokens &t);
    /// @copydoc Statement::execute
    Situation execute(Expression &ret, ExecuteResult &result, bool included = false);
    /// Check the syntax of a return statement.
    static bool isLegal(const Tokens &t);
    /// @copydoc Statement::build
    Situation build();
};

} // namespace Oblivia

#endif
