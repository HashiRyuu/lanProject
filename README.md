# Hashi language — a small C++ interpreter

A learning project that reads a **line-oriented text file** and executes simple commands for variables, printing, and integer arithmetic. It is implemented in C++ using string streams and maps.

This is a small interpreter prototype, **not a full compiler or general-purpose language**.

## Implemented commands

| Syntax | Behavior |
| --- | --- |
| `int x = 293` | Store an integer under the name `x` |
| `str name = hashi` | Store text under the name `name` |
| `print x` | Print a stored variable |
| `add x y` | Print `x + y` |
| `subtract x y` | Print `x - y` |
| `multiply x y` | Print `x * y` |
| `divide x y` | Print integer division `x / y` |

Commands are whitespace-delimited and process one line at a time. Arithmetic commands currently operate on integer variables, not general expressions.

## Build and run

Requires a C++ compiler with support for at least C++11.

On Linux or macOS:

```sh
g++ -std=c++11 main.cpp -o hashi
./hashi main.hashi
```

On Windows with MinGW-w64:

```powershell
g++ -std=c++11 main.cpp -o hashi.exe
.\hashi.exe main.hashi
```

The repository includes [`main.hashi`](main.hashi) as a sample program. Pass the input filename as a command-line argument.

Example input:

```text
str name = hashi
print name
int x = 12
int y = 4
add x y
divide x y
```

Expected output:

```text
hashi
16
3
```

## Execution and errors

Each nonblank line contains one command. Arithmetic uses signed 32-bit integers. Division truncates toward zero. The interpreter checks both variable names before computing a result.

Errors include the filename and line number on standard error. An invalid line produces no result, and later lines still run. The process exits with a nonzero status if a line fails, the filename is missing, or the file cannot be read.

## Implementation and limitations

`main.cpp` reads the program one line at a time. `Lexer.h` parses commands with a string stream and stores integers and strings in separate maps. The first declaration of a name in each map wins. If both maps contain the same name, `print` displays the integer.

String values use single spaces between words. The language supports neither quoted strings nor nested expressions.
