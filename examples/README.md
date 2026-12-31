# Oblivia examples

Run the numbered files from the repository root. Each is a complete program.
The files in [support](support/) are inputs to examples 10 and 11.

```sh
cmake -S . -B build
cmake --build build
./build/oblivia examples/01_hello.obl
```

Use the path to your executable if it differs. The [language guide](../docs/language.md)
explains each construct. In the last column, commas separate output lines except in the greetings in 01 and 09.

| Program | Try it for | Expected output |
| --- | --- | --- |
| [01 Hello](01_hello.obl) | A single statement and an explicit newline | `Hello, Oblivia!` |
| [02 Values](02_values.obl) | Comments, defaults, dynamic types, strings, escapes, indexing and `null` | See below |
| [03 Operators](03_operators.obl) | Arithmetic, comparisons, logic, precedence, chained and compound assignments | `14, 20, 1.5, -1, 2, 1, 1, 1` |
| [04 Control flow](04_control_flow.obl) | Blocks, shadowing, `if`, `else`, `while`, `break` and `continue` | `1 + 3 + 5 = 9` |
| [05 Containers](05_containers.obl) | Arrays, nested indexing, objects, adding fields and copying | `{ tea 2 null }, { tea 3 null }, null, tea, 1, 3, 0` |
| [06 References](06_references.obl) | Borrowing elements and attributes, moving values, rebinding and lifetime | `6, null, 6, 12, null, 5` |
| [07 Functions](07_functions.obl) | Recursion, function parameters, copies, references, nested calls and early return | `120, 10, 1, 8, null` |
| [08 Call order](08_call_order.obl) | Dynamic scope, side effects, loop conditions, empty returns and explicit zero | `42, 4, 0, 3, -1, 7, null, null, 0` |
| [09 Scan](09_scan.obl) | Reading a name and a badge number as strings | `Hello, Ada Lovelace!` then `Badge 007` |
| [10 Include and execute](10_include_execute.obl) | Loading [definitions](support/prices.inc) and evaluating a string | `Total: 10` |
| [11 External programs](11_external.obl) | Starting a [shell script](support/receipt.sh), reading stdout and handling failure | `Empty order: 0, Tea shop: 10, 1, Error: receipt unavailable` |
| [12 Numbers](12_numbers.obl) | Exact integers, promotion, fractional division, infinity and NaN | `18446744073709551615, 1, 1, 2.5, 5, 1, 0` |
| [13 Files](13_files.obl) | Replace `oblivia-notes.txt` in the working directory, append two lines and read it back | `Shopping list, Tea, Milk` |
| [14 Null and zero](14_null_and_zero.obl) | Skip missing prices, identify free items and move a total into a receipt | `unknown, free, paid, null, 5` |

## 02 — Strings and missing values

The fourth line contains a tab between the quoted name and the path.

```text
null
iced tea!
i
"tea"	C:\menu
unknown
priced
null
```

## 09 — Interactive input

Enter two lines, or supply them through a pipe in a POSIX shell.

```sh
printf 'Ada Lovelace\n007\n' | ./build/oblivia examples/09_scan.obl
```

## 11 — External programs

This example needs POSIX `sh` and `awk` on `PATH`. The final call
deliberately exits with status 1 to demonstrate how the caller reads stderr.

On Windows, run `build_windows\oblivia.exe examples\11_external_windows.obl`
from the repository root. It calls [receipt.bat](support/receipt.bat)
through `cmd.exe` and produces the same output.
