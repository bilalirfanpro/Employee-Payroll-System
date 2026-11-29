// Unit tests for the payroll logic in payroll.h / payroll.cpp.
// Built and run via `make test`. Exits non-zero if any test fails.

#include "payroll.h"

#include <cmath>
#include <iostream>
#include <string>

namespace {

int g_failures = 0;

void expectNear(const std::string& what, double actual, double expected) {
    if (std::fabs(actual - expected) > 1e-9) {
        std::cerr << "FAIL: " << what << ": expected " << expected << ", got " << actual << "\n";
        ++g_failures;
    } else {
        std::cout << "PASS: " << what << "\n";
    }
}

void expectTrue(const std::string& what, bool condition) {
    if (!condition) {
        std::cerr << "FAIL: " << what << "\n";
        ++g_failures;
    } else {
        std::cout << "PASS: " << what << "\n";
    }
}

void expectString(const std::string& what, const std::string& actual,
                  const std::string& expected) {
    if (actual != expected) {
        std::cerr << "FAIL: " << what << ": expected \"" << expected << "\", got \"" << actual
                  << "\"\n";
        ++g_failures;
    } else {
        std::cout << "PASS: " << what << "\n";
    }
}

Employee makeBaseEmployee() {
    Employee emp;
    emp.id = 7;
    emp.name = "Test Person";
    emp.hourly_rate = 20.0;
    emp.hours_worked = 40.0;
    emp.overtime_hours = 5.0;
    emp.overtime_rate = 30.0;
    emp.allowance = 100.0;
    emp.tax_deduction = 50.0;
    return emp;
}

void testSalaryMath() {
    const Employee emp = makeBaseEmployee();
    // base 20*40 = 800, overtime 30*5 = 150, allowance 100, tax 50.
    expectNear("overtime pay", overtimePay(emp), 150.0);
    expectNear("gross salary", grossSalary(emp), 1050.0);
    expectNear("net salary", netSalary(emp), 1000.0);
    expectTrue("tax within gross is not an overrun", !taxExceedsGross(emp));

    // Zero hours: only allowance and tax remain.
    Employee zero = makeBaseEmployee();
    zero.hourly_rate = 0.0;
    zero.hours_worked = 0.0;
    zero.overtime_hours = 0.0;
    zero.overtime_rate = 0.0;
    zero.allowance = 200.0;
    zero.tax_deduction = 50.0;
    expectNear("zero hours net salary", netSalary(zero), 150.0);

    // Overtime-only employee.
    Employee ot = makeBaseEmployee();
    ot.hourly_rate = 0.0;
    ot.hours_worked = 0.0;
    ot.overtime_hours = 10.0;
    ot.overtime_rate = 25.0;
    ot.allowance = 0.0;
    ot.tax_deduction = 0.0;
    expectNear("overtime-only gross salary", grossSalary(ot), 250.0);

    // No tax: net equals gross.
    Employee noTax = makeBaseEmployee();
    noTax.tax_deduction = 0.0;
    expectNear("zero tax keeps net equal to gross", netSalary(noTax), grossSalary(noTax));

    // Tax larger than gross: negative net, and the overrun is detected.
    Employee over = makeBaseEmployee();
    over.hourly_rate = 10.0;
    over.hours_worked = 1.0;
    over.overtime_hours = 0.0;
    over.overtime_rate = 0.0;
    over.allowance = 0.0;
    over.tax_deduction = 500.0;
    expectTrue("tax exceeding gross is detected", taxExceedsGross(over));
    expectNear("negative net when tax exceeds gross", netSalary(over), -490.0);
}

void testValidation() {
    std::string error;

    const Employee good = makeBaseEmployee();
    expectTrue("valid employee passes validation", validateEmployee(good, error));

    Employee bad = makeBaseEmployee();
    bad.hourly_rate = -1.0;
    expectTrue("negative hourly rate is rejected", !validateEmployee(bad, error));
    expectTrue("rejection explains the problem", !error.empty());

    bad = makeBaseEmployee();
    bad.hours_worked = -5.0;
    expectTrue("negative hours worked is rejected", !validateEmployee(bad, error));

    bad = makeBaseEmployee();
    bad.overtime_hours = -1.0;
    expectTrue("negative overtime hours is rejected", !validateEmployee(bad, error));

    bad = makeBaseEmployee();
    bad.overtime_rate = -1.0;
    expectTrue("negative overtime rate is rejected", !validateEmployee(bad, error));

    bad = makeBaseEmployee();
    bad.allowance = -1.0;
    expectTrue("negative allowance is rejected", !validateEmployee(bad, error));

    bad = makeBaseEmployee();
    bad.tax_deduction = -1.0;
    expectTrue("negative tax deduction is rejected", !validateEmployee(bad, error));

    bad = makeBaseEmployee();
    bad.name = "";
    expectTrue("empty name is rejected", !validateEmployee(bad, error));

    bad = makeBaseEmployee();
    bad.id = 0;
    expectTrue("zero id is rejected", !validateEmployee(bad, error));

    bad = makeBaseEmployee();
    bad.id = -3;
    expectTrue("negative id is rejected", !validateEmployee(bad, error));

    // Boundary values must be accepted.
    Employee boundary = makeBaseEmployee();
    boundary.hourly_rate = 0.0;
    boundary.hours_worked = 0.0;
    boundary.overtime_hours = 0.0;
    boundary.overtime_rate = 0.0;
    boundary.allowance = 0.0;
    boundary.tax_deduction = 0.0;
    boundary.id = 1;
    expectTrue("zero amounts are accepted", validateEmployee(boundary, error));
}

void testFormatMoney() {
    expectString("formats two decimals", formatMoney(12.5), "12.50");
    expectString("formats zero", formatMoney(0.0), "0.00");
    expectString("formats negatives", formatMoney(-5.1), "-5.10");
    expectString("rounds up", formatMoney(12.3462), "12.35");
    expectString("rounds down", formatMoney(12.3442), "12.34");
    expectString("hides float noise", formatMoney(0.1 + 0.2), "0.30");
    expectString("formats large amounts", formatMoney(1234567.891), "1234567.89");
}

}  // namespace

int main() {
    testSalaryMath();
    testValidation();
    testFormatMoney();

    if (g_failures != 0) {
        std::cerr << "\n" << g_failures << " test(s) FAILED\n";
        return 1;
    }
    std::cout << "\nAll tests passed.\n";
    return 0;
}
