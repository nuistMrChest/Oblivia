# Testing Oblivia

Configure a native build from the repository root with CMake and GoogleTest
installed. CMake uses the installed GoogleTest package and does not download
dependencies. On Debian, the development package is `libgtest-dev`.

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --no-tests=error --output-on-failure
```

The `unit` label selects only the GoogleTest cases. With POSIX `sh` on `PATH`,
CMake also registers `tests/functions.sh` as the `functions` test. It uses
standard Unix utilities and checks scripts, REPL recovery and process I/O.

Multi-configuration generators need the
matching build configuration, for example `--config Release` for the build
and `-C Release` for CTest.

| File | What it checks |
| --- | --- |
| `lexer_test.cpp` | Token classification, calls, escapes, malformed input, operator binding and REPL commands |
| `value_test.cpp` | Numeric operations, byte strings, container copies, reference ownership and expiration |
| `null_test.cpp` | Null storage, default values, copies, moves, returns, arithmetic errors and numeric truthiness |
| `expression_test.cpp` | Evaluation, precedence, type checks, snapshots, invalidated slots and diagnostics |
| `statement_test.cpp` | Syntax, control flow, moves, dynamic code, includes, input and session recovery |
| `function_test.cpp` | Call frames, recursion, dynamic lookup, side effects, callable identity and returning references |
| `process_test.cpp` | Process I/O, argument boundaries, large transfers, exit status and external function results |
| `interpreter_test.cpp` | File entry point, diagnostics and cleanup |

The [runtime fixture](runtime_test.h) keeps names alive between statements
in one test. It checks the frame stack and clears the name table at teardown.
The process tests launch the compiled [helper](process_fixture.cpp) directly.
CTest limits every GoogleTest case to 15 seconds, including pipe tests.

Run the null regression cases with `ctest --test-dir build -R Null --output-on-failure`.
Each source of null has a named case that checks its type, payload, equality and printed copy.

Run shuffled repetitions in one process to check for state leaking between tests.

```sh
./build/test/oblivia_tests --gtest_shuffle --gtest_repeat=3
```

## API reference

Install Doxygen before configuring, then run
`cmake --build build --target api_docs`. Open `build/api/html/index.html`.
Generated pages stay inside the build directory.

### Windows and Wine

On Windows, CTest runs `tests\functions.bat` with `cmd.exe`. It checks
recursion, evaluation order, references, the Windows receipt example and
REPL error recovery. The shell suite also exercises argument quoting and
large pipes. Run the batch suite directly from the repository root with

```bat
tests\functions.bat build_windows\oblivia.exe
```

For a Windows executable built on Linux, use

```sh
wine cmd /d /c 'tests\functions.bat build_windows\oblivia.exe'
```
