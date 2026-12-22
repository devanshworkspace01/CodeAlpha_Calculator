# CodeAlpha - Basic Calculator (C)

Task 1 (Basic) for the **CodeAlpha C Programming Internship**.

A portable ISO C11 calculator that performs basic arithmetic operations (`+`, `-`, `*`, `/`) using a `switch-case` statement with robust input validation and division-by-zero protection.

## Features
- Addition (`+`), Subtraction (`-`), Multiplication (`*`), Division (`/`) via `switch-case`
- Continuous loop for multiple calculations in one session
- Safe `fgets` + `strtod` input validation (rejects empty input, trailing garbage, overly long lines, and out-of-range values)
- Explicit division-by-zero check and `-0.0` normalization

## Complexity Analysis
| Operation | Time Complexity | Auxiliary Space |
| --- | --- | --- |
| Single calculation (`+`, `-`, `*`, `/`) | `O(1)` | `O(1)` |
| Session with `k` calculations | `O(k)` | `O(1)` |

## Build & Run
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror calculator.c -o calculator
./calculator
```
On Windows (PowerShell / CMD):
```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror calculator.c -o calculator.exe
.\calculator.exe
```

## Sample Output
```text
Enter first number : 25
Enter operator (+, -, *, /): /
Enter second number: 4
Result: 25 / 4 = 6.25
```
