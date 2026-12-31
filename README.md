# Oblivia

![Oblivia logo](logo.png)

Oblivia is a lightweight, dynamically typed scripting language with a C++23
interpreter. Run a file, try statements in the REPL, or call an external
program using the same syntax as an Oblivia function.

[Language guide](docs/language.md) · [14 runnable examples](examples/README.md) · [Testing and API docs](test/README.md)

```text
{
    ifn factorial(n) {
        if n <= 1: return 1;
        return n * factorial(n - 1);
    }

    print factorial(5);
    print "\n";
}
```

This prints `120`. A main file contains one statement. Wrap multiple
statements in a block as shown above.

## Quick start

Use CMake 3.24.4 or newer and a C++23 compiler. Run the commands from the
repository root so the examples can find their support files.

### Linux release on Alpine

**Build official Linux binaries on Alpine Linux with musl and full static
linking.** CMake's `Release` profile enables optimizations. The separate
`OBLIVIA_STATIC_RELEASE` option enables static linking and defaults to `OFF`.

On Alpine, install the build and inspection tools as root.

```sh
apk add --no-cache build-base cmake binutils file
```

From the repository root, build and check the release executable.

```sh
cmake -S . -B build_linux \
    -DCMAKE_BUILD_TYPE=Release \
    -DOBLIVIA_STATIC_RELEASE=ON \
    -DBUILD_TESTING=OFF
cmake --build build_linux --parallel
strip --strip-all build_linux/oblivia
file build_linux/oblivia
readelf -lW build_linux/oblivia | grep INTERP
readelf -dW build_linux/oblivia | grep NEEDED
./build_linux/oblivia examples/01_hello.obl
```

Expect `statically linked` and `stripped` in the `file` output. Both `grep`
commands should find no matches (exit status 1). The binary should have
neither an ELF interpreter nor shared-library dependencies. The example
should print `Hello, Oblivia!`.

Copy or publish **`build_linux/oblivia`** after these checks. If `readelf`
shows a loader such as `/lib/ld-musl-x86_64.so.1`, the executable requires
musl at runtime. On a system without that loader, the shell can report
`No such file or directory` even when the executable exists.

### Local development on Linux and macOS

Use a separate build directory for development and tests.


```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DOBLIVIA_STATIC_RELEASE=OFF
cmake --build build --parallel
./build/oblivia examples/01_hello.obl
```

### Windows with Visual Studio 2026

Windows releases use the static MSVC runtime. Run these commands in
PowerShell with the C++ desktop tools installed. Check that `cmake --help` lists
`Visual Studio 18 2026`. Use a separate build directory for each Visual Studio
version because CMake caches the generator.

```powershell
cmake -S . -B build_windows_vs2026 -G "Visual Studio 18 2026" -A x64
cmake --build build_windows_vs2026 --config Release --parallel
.\build_windows_vs2026\Release\oblivia.exe examples\01_hello.obl
```

The example prints `Hello, Oblivia!`. To run your own program, replace
the example path with the path to your `.obl` file.

### Interactive mode

Start the executable without a file argument. Enter one complete statement
per line. The REPL preserves variables and functions between lines and
prints an execution status after each statement.

```text
let price = 4;
ifn subtotal(quantity) { return price * quantity; }
print subtotal(3);
```

The last statement prints `12` followed by `Success`. Use `/help` for
commands, `/list_variables` to inspect bindings and `/exit` to quit.
Try `/scope`, `/scope_up` and `/scope_down` to explore nested scopes.

## Explore the language

`let price;` starts as `null`. A price of `0` means the item is free.
Use `if price != null:` to include free items and initialize numeric totals
with `let total = 0;`. See [Null and zero](examples/14_null_and_zero.obl).

| Topic | What to try | Example |
| --- | --- | --- |
| Values | Declare variables with `let`, concatenate strings and compare against `null` | [Values](examples/02_values.obl) |
| Numbers | Explore exact integers, automatic promotion, infinity and NaN | [Numbers](examples/12_numbers.obl) |
| Expressions | Group arithmetic, combine comparisons and update values with compound assignments | [Operators](examples/03_operators.obl) |
| Control flow | Use `if`, `else`, `while`, `break` and `continue` | [Control flow](examples/04_control_flow.obl) |
| Containers | Index fixed-length arrays and add named fields to objects | [Arrays and objects](examples/05_containers.obl) |
| References | Use `borrow` and `move`, then see what happens when a target goes out of scope | [References](examples/06_references.obl) |
| Functions | Define recursive functions with `ifn`, pass functions as arguments and `return` early | [Functions](examples/07_functions.obl) |
| Evaluation | Observe dynamic scope and how calls affect other operands | [Call order](examples/08_call_order.obl) |
| Files | Overwrite, append and read entire files | [File I/O](examples/13_files.obl) |
| Input | Read whole lines as strings with `scan` and write values with `print` | [Interactive input](examples/09_scan.obl) |
| Source code | Load definitions with `include` and evaluate a statement with `execute` | [Include and execute](examples/10_include_execute.obl) |
| Processes | Declare an external function with `ofn` and handle a failed process | [External programs](examples/11_external.obl) |

## Calling an external program

An `ofn` declaration fixes the executable and startup arguments. Each call
starts a new process, writes one line per argument to stdin, closes stdin
and waits for the program to finish.

This example uses the bundled [receipt helper](examples/support/receipt.sh).
It requires a POSIX shell (`sh`) on `PATH`.
On Windows, run [the batch version](examples/11_external_windows.obl) from the repository root.

```text
{
    ofn receipt "sh" "examples/support/receipt.sh" "Tea shop" "";
    let lines = receipt(6, "4");
    if lines[0] == null: print lines[1];
    else print lines[0] + ": " + lines[1] + "\n";
}
```

The helper receives `6` and `4` on separate lines. The script prints
`Tea shop: 10`. Output lines remain strings, including numeric text.
On failure, the result contains `null` followed by a diagnostic string.

The helper always emits a line on success. Other programs may return an
empty array when stdout is empty, so only index the first element when
the output contract guarantees one. See the [external function rules](docs/language.md#external-functions)
for accepted input types and error handling.

Run only trusted scripts. `include`, `execute` and `ofn` can run code with
the interpreter's permissions.

## Development

### Unit tests

Install GoogleTest before configuring the build. On Debian the package is
`libgtest-dev`. The tests link against the same `oblivia_core` library as the
interpreter. The functions regression test uses `cmd.exe` on Windows and POSIX `sh` with standard Unix utilities elsewhere.

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --no-tests=error --output-on-failure
```

For the Visual Studio build, use `ctest --test-dir build_windows_vs2026 -C Release --no-tests=error --output-on-failure`.
See the [test guide](test/README.md) for individual suites and shuffled runs.
To build only the interpreter and its core library, configure with
`-DBUILD_TESTING=OFF`.

### C++ API documentation

Install Doxygen and rerun CMake configuration to enable the `api_docs` target.

```sh
cmake --build build --target api_docs
```

Open `build/api/html/index.html` in a browser. For the design of function
calls, references and process communication, see the
[implementation notes in Chinese](docs/function-plan.md).

## License

Oblivia is distributed under the [MIT License](LICENSE).
