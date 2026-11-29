# Employee Payroll System

A small, robust console application in C++ that computes employee payroll from
hourly rates, overtime, allowances, and tax deductions — with strict input
validation and unit-tested salary math.

## Features

- Interactive menu for adding employee payroll records
- Full salary breakdown: base pay, overtime pay, gross salary, tax, and net salary
- Strict input validation: rejects negative amounts, non-numeric junk, and
  duplicate employee IDs within a session, with a clear message for each
- Multi-word employee names supported
- Warning when the tax deduction exceeds the gross salary (negative net pay)
- Deterministic money formatting with two decimal places (no floating-point
  display noise such as `$12.3450001`)
- Unit tests for all payroll math and validation rules

## Getting started

### Prerequisites

- A C++17 compiler (`g++` or `clang++`)
- `make` (optional, for the convenience targets)

### Build

Using make:

```sh
make
```

Or directly:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -o payroll main.cpp payroll.cpp
```

### Run

```sh
./payroll
```

### Example session

```text
Main Menu:
----------
Press 1 to Add and Display Employee Payroll
Press 2 to Quit
Enter your choice: 1

Adding a New Employee Payroll:
-------------------------------
Enter Employee ID (positive whole number): 101
Enter Employee Name: John Doe
Enter Hourly Rate: $25.50
Enter Hours Worked: 40
Enter Overtime Hours: 5
Enter Overtime Rate Per Hour: $38
Enter Allowance: $200
Enter Tax Deduction: $150.25

Payroll Details:
----------------
ID: 101
Name: John Doe
Hourly Rate: $25.50
Hours Worked: 40.00
Overtime Hours: 5.00
Overtime Rate Per Hour: $38.00
Total Hours Worked: 45.00
Overtime Pay: $190.00
Allowance: $200.00
Gross Salary: $1410.00
Tax Deduction: $150.25
Net Salary: $1259.75
```

## Salary formula

- Overtime pay = overtime rate per hour × overtime hours
- Gross salary = hourly rate × hours worked + overtime pay + allowance
- Net salary = gross salary − tax deduction

## Project structure

| Path | Purpose |
|------|---------|
| `main.cpp` | Console interface: menu and validated input |
| `payroll.h` / `payroll.cpp` | Payroll model, salary math, validation, formatting |
| `tests/test_payroll.cpp` | Unit tests for the payroll logic |
| `Makefile` | `all`, `test`, and `clean` targets |
| `.github/workflows/ci.yml` | CI: builds with g++ and clang++ (`-Werror`) and runs tests |

## Testing

```sh
make test
```

The test suite covers base/overtime/allowance/tax combinations, zero-hours and
overtime-only cases, tax-exceeds-gross detection, rejection of every negative
or empty field, and money formatting/rounding.

## License

Released under the MIT License — see [LICENSE](LICENSE).
