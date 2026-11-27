# MathLang

MathLang is a simple math programming language implemented in C++. It reads a `.math` file, splits statements into tokens, and interprets variable assignments and basic arithmetic operations. This is made for my academic project in Automata Theory, showcasing my understanding in the subject and C++ language.

## Installation

You need a C++ compiler with C++17 support, such as `g++`. No additional libraries or CMake are required.

Download this repository and open a terminal in the project folder. Build the executable with:

```sh
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o mathlang
```

Rebuild after changing the C++ source files.

## Usage

Run the included sample:

```sh
./mathlang examples/sample.math
```

Or create your own `.math` file:

```text
first = 12
second = 3
ADD first second
result = ANS
PRINT result
End Input Code
```

Run it by passing its path:

```sh
./mathlang path/to/your-file.math
```

The sample's results section is:

```text
OUTPUT RESULT
15
```

### Supported syntax

| Statement          | Description                                                  |
| ------------------ | ------------------------------------------------------------ |
| `first = 12`       | Assign a non-negative integer or decimal to a variable.      |
| `ADD first second` | Add two variables.                                           |
| `SUB first second` | Subtract the second variable from the first.                 |
| `MUL first second` | Multiply two variables.                                      |
| `DIV first second` | Divide the first variable by the second.                     |
| `result = ANS`     | Store the most recent arithmetic result.                     |
| `PRINT result`     | Include a variable in the results output.                    |
| `End Input Code`   | Stop reading the input file; optional if the file ends here. |

Use one statement per line, separate tokens with spaces, and write commands in uppercase. Arithmetic commands take variable names, not numeric literals. Store `ANS` in a variable before printing it.

Currently, `PRINT` statements are processed after all statements execute, so they show the final values of variables.

## Future Features

Possible improvements (not implemented yet):

- [ ] Negative number literals and more flexible expressions.
- [ ] Better error reporting for undefined variables and division by zero.
- [ ] Comments in `.math` files.
- [ ] An interactive command-line mode.
- [ ] Automated tests and CMake build support.
