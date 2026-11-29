#include "payroll.h"

#include <iomanip>
#include <sstream>

double overtimePay(const Employee& emp) {
    return emp.overtime_rate * emp.overtime_hours;
}

double grossSalary(const Employee& emp) {
    return emp.hourly_rate * emp.hours_worked + overtimePay(emp) + emp.allowance;
}

double netSalary(const Employee& emp) {
    return grossSalary(emp) - emp.tax_deduction;
}

bool taxExceedsGross(const Employee& emp) {
    return emp.tax_deduction > grossSalary(emp);
}

bool validateEmployee(const Employee& emp, std::string& error) {
    if (emp.name.empty()) {
        error = "employee name must not be empty.";
        return false;
    }
    if (emp.id <= 0) {
        error = "employee ID must be a positive whole number.";
        return false;
    }
    if (emp.hourly_rate < 0.0) {
        error = "hourly rate must not be negative.";
        return false;
    }
    if (emp.hours_worked < 0.0) {
        error = "hours worked must not be negative.";
        return false;
    }
    if (emp.overtime_hours < 0.0) {
        error = "overtime hours must not be negative.";
        return false;
    }
    if (emp.overtime_rate < 0.0) {
        error = "overtime rate must not be negative.";
        return false;
    }
    if (emp.allowance < 0.0) {
        error = "allowance must not be negative.";
        return false;
    }
    if (emp.tax_deduction < 0.0) {
        error = "tax deduction must not be negative.";
        return false;
    }
    error.clear();
    return true;
}

std::string formatMoney(double amount) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << amount;
    return out.str();
}
