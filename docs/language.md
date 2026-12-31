# Oblivia language guide

Oblivia executes statements. Start with [the runnable examples](../examples/README.md)
for a tour, or jump to [operators](#operators), [references](#references-and-move),
[functions](#internal-functions), or [external programs](#external-functions).

## Running a program

Run `oblivia file.obl` to execute a file. A main file contains **one statement**.
That statement can be a single `print`, as in [01](../examples/01_hello.obl),
or a block containing a sequence of statements.

```text
{
    let name = "Ada";
    print "Hello, " + name + "!\n";
}
```

End simple statements with `;`. A block uses `{ ... }` with no trailing
semicolon. An empty block `{}` is valid. An expression followed by `;` runs
for its side effects and discards its result. Use `print` to see the value.

### REPL

Run `oblivia` without arguments. Enter one complete statement per line,
including an entire function or block on one line. Bindings persist across
lines. The REPL prints the execution status after each statement.

```text
let base = 10;
ifn add(x) { return base + x; }
print add(5);
```

The last line prints `15` immediately followed by `Success`. Commands take
a line of their own without a semicolon.

| Command | Effect |
| --- | --- |
| `/help` | Show commands |
| `/list_variables` | List names, scope levels and stored types |
| `/scope` | Show the current scope level |
| `/scope_up` | Enter an inner scope |
| `/scope_down` | Destroy bindings at the current level and return to the parent |
| `/exit` | End the session |

Try `/scope_up`, `let base = 20;`, `print add(5);`, `/scope_down` and
`print add(5);` on separate lines. The two calls print `25` and `15`.

## Names, comments and values

Identifiers are case-sensitive and consist of ASCII letters and underscores.
Digits are invalid even after the first letter. Use `unit_price` instead of
`price2`. Avoid using language keywords as names.

```text
let print scan to from append if else while break continue
borrow move include execute ifn ofn return null
```

Use `//` for a line comment and `/* ... */` for a block comment. A `#` at
the beginning of a line also starts a comment. Inside an expression `#`
selects an element. See [02](../examples/02_values.obl).

| Type | Example | Notes |
| --- | --- | --- |
| Number | `let n = 2.5;` | Exact integers, floating-point values, infinity and NaN |
| String | `let word = "tea";` | A sequence of bytes in double quotes |
| Array | `let row[3];` | Fixed length, zero-based indices |
| Object | `let order@;` | Named attributes added at runtime |
| Reference | `borrow n, alias;` | Refers to a storage location |
| Function | `ifn square(x) { return x * x; }` | Internal or external callable value |
| Null | `let missing = null;` | A single value for absence |

### Variables and scope

`let name;` initializes a variable to `null`. Use `let name = expression;`
to provide an initial value. Variables can change type. A variable, a stored
array element or an object attribute can appear on the left of `=`.

```text
{
    let value;
    value = "outer";
    {
        let value = 42;
        print value;
        print "\n";
    }
    print value;
    print "\n";
}
```

This prints `42` and then `outer`. A name may shadow an outer binding.
Declaring the same name twice in one scope is an error. Leaving a scope
destroys its local bindings, including on an early return or error.

### Numbers and conditions

Use decimal numbers such as `0`, `12` and `3.5`. For negative values write
`0 - 3`. Unary minus is unsupported. All numeric values share one type.

Integers from `-18446744073709551615` through `18446744073709551615` are
stored exactly. Adding one to the upper bound promotes the result to
`long double` instead of wrapping to zero. Floating-point precision varies
by platform, so large values can lose precision after promotion.

Division keeps an exact integer quotient when possible. For example,
`6 / 3` gives `2` and `5 / 2` gives `2.5`. A floating-point result that is
integral and in range returns to integer storage. Remainder takes the sign
of the dividend, so `(0 - 7) % 3` gives `-1`.

The largest `long double` magnitude is reserved for infinity. Reaching or
exceeding it produces positive or negative infinity according to the sign.
Dividing a positive or negative number by zero also yields the corresponding
infinity. Expressions such as `0 / 0`, `5 % 0` and `inf - inf` (where
`let inf = 1 / 0;`) produce NaN. NaN compares unequal to itself and all
ordered comparisons with it are false.

Conditions require a number, possibly through a reference. Zero and NaN
are false. All other numbers, including both infinities, are true.
Comparisons and logical operators produce `1` or `0`. There are no separate
boolean literals. Try [12 Numbers](../examples/12_numbers.obl).

### Strings and input

`+` concatenates two strings. `+=` appends to a string binding.
`word[0]` returns a one-byte string. Indexing counts bytes, so a single
index can select only part of a UTF-8 character. Individual bytes cannot
be assigned through an index.

| Escape | Meaning | Escape | Meaning |
| --- | --- | --- | --- |
| `\n` | Newline | `\r` | Carriage return |
| `\t` | Horizontal tab | `\v` | Vertical tab |
| `\"` | Double quote | `\\` | Backslash |
| `\a` | Alert | `\b` | Backspace |
| `\f` | Form feed | `'` | A literal apostrophe needs no escape |

`\'` is invalid. `print expression;` writes the value without adding a newline.
`scan destination;` reads a whole line into a writable location as a string,
excluding the line ending. Spaces and leading zeros survive. Try
[09](../examples/09_scan.obl) with the lines `Ada Lovelace` and `007`.

```text
{
    let name;
    scan name;
    print "Hello, " + name + "!\n";
}
```

### File input and output

Since v0.8.0, `to`, `from` and `append` are reserved words. Rename any
variables or functions that used these names. Quoted strings are unaffected.

```text
{
    let path = "notes.txt";
    print "First line\n" to path;
    print "Second line\n" to path append;
    let text;
    scan text from "notes" + ".txt";
    print text;
}
```

Both write modes create a missing file. The first write replaces any
existing contents. The second adds bytes at the end. File output uses the
same formatting as `print` and adds no spaces or line breaks.

`scan target from path;` reads the whole file into a string, including
all line endings and any trailing newline. An empty file yields `""`.
The destination can also be an array element or object field.

A path can be any string expression, including a function call. Relative
paths start in the interpreter's working directory. File output formats
the value before evaluating the path. File input evaluates the path before
resolving the destination. A failed open or read leaves the destination
unchanged.

A non-string path reports `NotString`. An invalid path or an open failure
reports `BadPath`. Errors during reading or writing report `FileReadError`
or `FileWriteError`. A failed write can leave a partial file.

Try [13 Files](../examples/13_files.obl) in a directory where it is safe
to replace `oblivia-notes.txt`.

### Null

`null` can be copied, assigned, printed and compared for equality. It equals
only `null`. It differs from `0`, `""` and `"null"`. Printing it writes `null`.
Check for a missing value before using it as a number. In
[14 Null and zero](../examples/14_null_and_zero.obl), a missing price is
skipped, a zero price counts as free and a positive price counts as paid.

| Operation | Where you get `null` |
| --- | --- |
| `let price;` | The declared variable |
| `let row[3];` or `let row # 3;` | Each new slot |
| `order += line;` or `order + line` | The new field in the updated object or copy |
| `move source, destination;` | The source after transfer to a different location |
| `return;` or reaching the end of an internal function | The call result |
| A borrowed target goes out of scope | Each direct reference holder |

When updating older scripts, initialize counters and totals explicitly.
For example, `let count; count += 1;` fails because `count` starts as
`null`. Use `let count = 0; count += 1;` to start counting from zero.

```text
{
    let price;
    if price == null: print "unknown\n";
    price = 0;
    if price != null: print "known\n";
}
```

Arithmetic, ordering, logical operations, compound assignments and direct
conditions such as `if price: ...` fail when `price` is null. A missing name
is an error. An expired direct reference becomes null.

## Operators

Higher precedence binds more tightly. Parentheses group expressions.
[03](../examples/03_operators.obl) exercises all arithmetic, comparison,
logical and assignment operators.

| Precedence | Operators | Meaning | Associativity |
| --- | --- | --- | --- |
| 8 | `[i]`, `#`, `->` | Index or select an attribute | Left |
| 7 | `!` | Logical negation | Right |
| 6 | `*`, `/`, `%` | Multiply, divide, remainder | Left |
| 5 | `+`, `-` | Add, concatenate, extend an object, subtract | Left |
| 4 | `>`, `<`, `>=`, `<=` | Numeric ordering | Left |
| 3 | `==`, `!=` | Equality and inequality | Left |
| 2 | `&&` | Logical AND | Left |
| 1 | `\|\|` | Logical OR | Left |
| 0 | `=`, `+=`, `-=`, `*=`, `/=`, `%=` | Assignment and compound assignment | Right |

For example, `2 + 3 * 4` gives `14` and `(2 + 3) * 4` gives `20`.
`a = b = 10;` assigns to `b` first. `1 = 1;` fails because a literal has no
writable location. Calls have a separate [evaluation rule](#call-order).

## Arrays and objects

See [05](../examples/05_containers.obl) for a complete order and receipt.

```text
{
    let row[3];
    row[0] = "tea";
    row[1] = 2;
    // The third slot stays null.
    let order@;
    order += line;
    order->line = row;
    let receipt = order + paid;
    receipt->paid = 1;
    print receipt->line[0];
    print "\n";
}
```

- `let row[3];` and `let row # 3;` allocate three slots initialized to `null`.
  `row[1]` and `row#(1)` select the second slot. Use nonnegative integer
  indices smaller than the length. Nested indexing such as `table[0][1]` works.
- `let order@;` creates an empty object. `order += line;` adds a field
  initialized to `null`. The field name is an identifier. `order + paid` creates
  an extended copy. Use `->` to read or write a field that already exists.
- Ordinary copies of arrays and objects have independent storage. Elements
  and attributes may hold different types. Copying a reference preserves
  its target. Directly assigning a function into a container is disallowed.
- Array equality checks length and elements in order. The current object
  comparison checks attribute values in insertion order and ignores field
  names. References inside containers compare by target identity.

## References and move

[06](../examples/06_references.obl) follows a reference through a move,
rebinding and scope exit.

```text
{
    let stock = 8;
    borrow stock, count;
    borrow count, view;
    count -= 2;
    print stock;
    print "\n";
    let saved;
    move count, saved;
    print view;
    print "\n";
    print saved;
    print "\n";
}
```

The output is `6`, `null` and `6` on separate lines.

- `borrow source, name;` creates a new binding to an existing variable,
  array element or object attribute. The source must have a stable location.
  `let another = count;` copies the reference.
- Reading a reference follows its chain. Numeric compound assignment such
  as `count -= 2;` updates the target. Plain `count = 5;` replaces the
  reference itself. `view` still refers to `count`.
- `move source, destination;` follows references on both sides, transfers
  a number, string, array or object and resets the source to `null`.
  Both locations must already exist. Moving a container into one of its own
  elements or vice versa is invalid. Moving a location to itself leaves it unchanged.
- When the target dies, each direct holder becomes `null`. In the chain
  `view → count → stock`, destroying `stock` leaves `view` pointing at
  `count`. Assigning a fresh value to `count` makes it visible through `view`.

## Control flow

[04](../examples/04_control_flow.obl) sums the odd numbers from 1 through 6.

```text
{
    let n = 0;
    while n < 10: {
        n += 1;
        if n == 2: continue;
        if n > 3: break;
        if n == 1: print "one\n";
        else print "three\n";
    }
}
```

`if condition: statement` and `while condition: statement` each take one
statement, which may be a block. `else statement` has no colon. It pairs
with the nearest unmatched preceding `if` in the same block. `continue;`
rechecks the nearest loop condition. `break;` exits that loop. Neither
can jump across a function call.

## Internal functions

`ifn name(parameters) statement` declares a function. Use parentheses even
for zero parameters. Parameter names must be distinct. A function declaration
binds a value without running its body.

```text
{
    ifn factorial(n) {
        if n <= 1: return 1;
        return n * factorial(n - 1);
    }
    ifn apply(f, x) { return f(x); }
    let product = factorial;
    borrow product, alias;
    print apply(alias, 5);
    print "\n";
}
```

This prints `120`. [07](../examples/07_functions.obl) also shows nested calls,
a grouped target `(add)(a, b)`, a single-statement body
`ifn identity(value) return value;`, a returned reference and an early
return from inside a loop.

- Each call creates a fresh scope. Argument count must match. Ordinary
  arguments are copied. References keep their targets. A function can be
  passed as an argument, copied with `let product = factorial;` or borrowed.
- Name lookup uses **dynamic scope**. The function checks its locals and
  parameters, then the active caller scopes. A function does not capture
  the environment where it was declared.
- `return expression;` immediately exits the function. `return;` and reaching
  the end both yield `null`, just like `return null;`. Use `return 0;` for a
  numeric zero. A return outside a function is invalid.
- A reference to a surviving caller location may be returned. A reference
  to a local that is about to die is rejected, including inside a returned
  array or object.
- A function binding can be overwritten with an ordinary value. Plain
  assignment cannot install a function value. Returning a function value
  directly is also disallowed.
- Internal functions compare by body tokens, ignoring whitespace, comments,
  declaration names and parameter lists. Identifiers in the body still
  count. External functions compare by program and startup argument tokens.
  An internal and an external function always differ.

### Call order

[08](../examples/08_call_order.obl) illustrates the effect of calls on
ordinary operands.

```text
{
    let x = 1;
    ifn step() { x += 1; return x; }
    print x + step();
    print "\n";
    print 0 && step();
    print "\n";
    print x;
    print "\n";
}
```

This prints `4`, `0` and `3`. Calls are evaluated before ordinary operators
read their operands. The first `step()` changes `x` to `2` before addition.
The second runs even though the left side of `&&` is zero.

Sibling calls in `f() + g()` run left to right. For `add(f(), g())` the
argument evaluation order is unspecified. Each argument is evaluated once
in the caller and keeps its position. The call target is selected before
its arguments. A loop condition evaluates its calls on every check.

## External functions

`ofn name "program" "argument" ...;` binds a program with zero or more
fixed startup arguments. Each call starts a fresh process and waits for
it to finish. The interpreter passes arguments directly without a shell.
There is no timeout.

Run [11](../examples/11_external.obl) from the repository root with a POSIX shell
available as `sh`. Its [helper](../examples/support/receipt.sh) always
prints at least one line on success.

```text
{
    ofn receipt "sh" "examples/support/receipt.sh" "Tea shop" "";
    let lines = receipt(6, "4");
    if lines[0] == null: print lines[1];
    else print lines[0] + ": " + lines[1] + "\n";
}
```

This prints `Tea shop: 10`. The distinction between the two argument lists
matters.

| Channel | Example | Behavior |
| --- | --- | --- |
| Startup arguments | `"Tea shop" ""` | Two distinct arguments, including an empty one |
| Standard input | `receipt(6, "4")` | Writes `6\n4\n` and closes stdin |
| Successful stdout | `Tea shop\n10\n\n` | Returns three strings, `"Tea shop"`, `"10"` and `""` |
| Failed process | Nonzero exit or startup failure | Returns two elements, `null` and a nonempty diagnostic string |

Use UTF-8 text. Numbers use their printed form. References are followed.
Strings containing CR or LF, arrays, objects, functions and `null` are
rejected before launch. Zero arguments write no bytes. One empty string
writes one newline.

Output accepts LF and CRLF. A final unterminated line is kept. A trailing
line ending creates no extra element. **Empty stdout returns an empty array.**
Index `0` is invalid in that case. If you need to inspect the first element,
choose a helper that always emits a status line on success.

Successful stderr is forwarded. On failure the interpreter discards partial
stdout and uses stderr when available, otherwise a system or exit diagnostic.
Argument evaluation errors remain interpreter errors.

## Include and execute

[10](../examples/10_include_execute.obl) uses both forms.

```text
{
    include "examples/support/prices.inc";
    let amount = subtotal(3);
    execute "amount -= 2;";
    print amount;
    print "\n";
}
```

This prints `10`. `include expression;` reads a string path relative to the
process working directory. An included file can contain several statements
without outer braces. Its top-level declarations enter the including scope.

`execute expression;` runs a string containing one complete Oblivia statement
in a nested scope. Use a block for several statements. It can update existing
outer bindings. Declarations local to that execution disappear on exit.

Only run trusted code. Included files and executed strings can start external
programs with the interpreter's permissions.

## Diagnosing errors

Try each line separately in the REPL. A failed statement ends the current
block. The REPL accepts another statement afterward.

| Input | Diagnostic | Reason |
| --- | --- | --- |
| `print missing;` | `VariableNotFound` | No visible binding |
| `print null + 1;` | `NotCalcutalable` | Null cannot participate in arithmetic |
| `if null: print 1;` | `NotBoolean` | Conditions require numbers |
| `1 = 1;` | `NotAssignable` | The left side has no writable location |
| `ifn bad(a, a) {}` | `Ilegal Statement` | Duplicate parameter |
| `null();` | `BadFunctionCall` | The target is not callable |

Diagnostic names above follow the interpreter's current spelling.
