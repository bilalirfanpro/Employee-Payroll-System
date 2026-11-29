#ifndef PAYROLL_H
#define PAYROLL_H

#include <string>

// Payroll data for a single employee. Money fields are in dollars,
// hour fields are in hours.
struct Employee {
    int id = 0;
    std::string name;
    double hourly_rate = 0.0;
    double hours_worked = 0.0;
    double overtime_hours = 0.0;
    double overtime_rate = 0.0;
    double allowance = 0.0;
    double tax_deduction = 0.0;
};

// Overtime pay = overtime rate per hour * overtime hours.
double overtimePay(const Employee& emp);

// Gross salary = base pay + overtime pay + allowance.
double grossSalary(const Employee& emp);

// Net salary = gross salary - tax deduction.
double netSalary(const Employee& emp);

// True when the tax deduction is larger than the gross salary.
bool taxExceedsGross(const Employee& emp);

// Checks that the name is non-empty, the ID is positive, and all money
// and hour fields are non-negative. On failure, fills 'error' with a
// description of the first problem found and returns false.
bool validateEmployee(const Employee& emp, std::string& error);

// Formats an amount as a plain decimal string with exactly two decimals,
// e.g. formatMoney(12.5) == "12.50". Avoids floating-point display noise.
std::string formatMoney(double amount);

#endif  // PAYROLL_H
