// Employee Payroll System - interactive console front end.
// All payroll math and validation live in payroll.h / payroll.cpp so they
// can be unit tested independently of the user interface.

#include "payroll.h"

#include <cctype>
#include <cmath>
#include <iostream>
#include <set>
#include <sstream>
#include <string>

namespace {

const char* kWhitespace = " \t\r\n";

std::string trim(const std::string& text) {
    const std::string::size_type begin = text.find_first_not_of(kWhitespace);
    if (begin == std::string::npos) {
        return "";
    }
    const std::string::size_type end = text.find_last_not_of(kWhitespace);
    return text.substr(begin, end - begin + 1);
}

std::string toLower(std::string text) {
    for (char& c : text) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

// Reads one line of input. Returns false when the input stream ends (EOF).
bool readLine(const std::string& prompt, std::string& line) {
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, line));
}

// Parses a whole line as a finite decimal number. Rejects trailing junk
// such as "50abc" and non-finite values such as "nan"/"inf".
bool parseDouble(const std::string& text, double& out) {
    std::istringstream in(trim(text));
    double value = 0.0;
    if (!(in >> value) || !std::isfinite(value)) {
        return false;
    }
    char extra = '\0';
    if (in >> extra) {
        return false;
    }
    out = value;
    return true;
}

// Parses a whole line as an integer. Rejects trailing junk such as "12x"
// and non-integers such as "3.5".
bool parseInt(const std::string& text, int& out) {
    std::istringstream in(trim(text));
    int value = 0;
    if (!(in >> value)) {
        return false;
    }
    char extra = '\0';
    if (in >> extra) {
        return false;
    }
    out = value;
    return true;
}

// Prompts until the user enters a finite number >= min. Returns false on EOF.
bool readAmount(const std::string& prompt, double min, double& out) {
    while (true) {
        std::string line;
        if (!readLine(prompt, line)) {
            return false;
        }
        double value = 0.0;
        if (parseDouble(line, value) && value >= min) {
            out = value;
            return true;
        }
        std::cout << "Invalid input. Please enter a number greater than or equal to "
                  << min << ".\n";
    }
}

// Prompts until the user enters a whole number >= min. Returns false on EOF.
bool readIntAtLeast(const std::string& prompt, int min, int& out) {
    while (true) {
        std::string line;
        if (!readLine(prompt, line)) {
            return false;
        }
        int value = 0;
        if (parseInt(line, value) && value >= min) {
            out = value;
            return true;
        }
        std::cout << "Invalid input. Please enter a whole number greater than or equal to "
                  << min << ".\n";
    }
}

// Prompts until the user answers y/yes or n/no. Returns false on EOF.
bool readYesNo(const std::string& prompt, bool& yes) {
    while (true) {
        std::string line;
        if (!readLine(prompt, line)) {
            return false;
        }
        const std::string answer = toLower(trim(line));
        if (answer == "y" || answer == "yes") {
            yes = true;
            return true;
        }
        if (answer == "n" || answer == "no") {
            yes = false;
            return true;
        }
        std::cout << "Please enter 'y' or 'n'.\n";
    }
}

// Reads and validates one employee record. Returns false on EOF.
bool readEmployee(std::set<int>& seen_ids, Employee& emp) {
    while (true) {
        if (!readIntAtLeast("Enter Employee ID (positive whole number): ", 1, emp.id)) {
            return false;
        }
        if (seen_ids.count(emp.id) != 0) {
            std::cout << "Employee ID " << emp.id
                      << " is already used in this session. Please enter a different ID.\n";
            continue;
        }
        break;
    }
    seen_ids.insert(emp.id);

    while (true) {
        std::string line;
        if (!readLine("Enter Employee Name: ", line)) {
            return false;
        }
        emp.name = trim(line);
        if (!emp.name.empty()) {
            break;
        }
        std::cout << "Name must not be empty.\n";
    }

    return readAmount("Enter Hourly Rate: $", 0.0, emp.hourly_rate) &&
           readAmount("Enter Hours Worked: ", 0.0, emp.hours_worked) &&
           readAmount("Enter Overtime Hours: ", 0.0, emp.overtime_hours) &&
           readAmount("Enter Overtime Rate Per Hour: $", 0.0, emp.overtime_rate) &&
           readAmount("Enter Allowance: $", 0.0, emp.allowance) &&
           readAmount("Enter Tax Deduction: $", 0.0, emp.tax_deduction);
}

// Formats an amount as dollars, e.g. "$12.50" or "-$490.00".
std::string formatDollars(double amount) {
    if (amount < 0.0) {
        return "-$" + formatMoney(-amount);
    }
    return "$" + formatMoney(amount);
}

void displayPayroll(const Employee& emp) {
    std::cout << "\nPayroll Details:\n";
    std::cout << "----------------\n";
    std::cout << "ID: " << emp.id << "\n";
    std::cout << "Name: " << emp.name << "\n";
    std::cout << "Hourly Rate: " << formatDollars(emp.hourly_rate) << "\n";
    std::cout << "Hours Worked: " << formatMoney(emp.hours_worked) << "\n";
    std::cout << "Overtime Hours: " << formatMoney(emp.overtime_hours) << "\n";
    std::cout << "Overtime Rate Per Hour: " << formatDollars(emp.overtime_rate) << "\n";
    std::cout << "Total Hours Worked: "
              << formatMoney(emp.hours_worked + emp.overtime_hours) << "\n";
    std::cout << "Overtime Pay: " << formatDollars(overtimePay(emp)) << "\n";
    std::cout << "Allowance: " << formatDollars(emp.allowance) << "\n";
    std::cout << "Gross Salary: " << formatDollars(grossSalary(emp)) << "\n";
    std::cout << "Tax Deduction: " << formatDollars(emp.tax_deduction) << "\n";
    std::cout << "Net Salary: " << formatDollars(netSalary(emp)) << "\n";
    if (taxExceedsGross(emp)) {
        std::cout << "WARNING: tax deduction exceeds gross salary; net salary is negative.\n";
    }
    std::cout << "\n";
}

// Runs the add/display loop. Returns false when the input stream ends (EOF).
bool addAndDisplayPayroll() {
    std::set<int> seen_ids;
    while (true) {
        std::cout << "\nAdding a New Employee Payroll:\n";
        std::cout << "-------------------------------\n";
        Employee emp;
        if (!readEmployee(seen_ids, emp)) {
            return false;
        }

        std::string error;
        if (!validateEmployee(emp, error)) {
            std::cout << "Cannot record payroll: " << error << "\n";
        } else {
            displayPayroll(emp);
        }

        bool again = false;
        if (!readYesNo("Do you want to add and display another employee's payroll? (y/n): ",
                       again)) {
            return false;
        }
        if (!again) {
            return true;
        }
    }
}

}  // namespace

int main() {
    std::cout << "\nWelcome to the Employee Payroll System\n";
    std::cout << "========================================\n";
    std::cout << "This program helps calculate employee salaries based on hourly "
                 "rates, overtime, allowances, and tax deductions.\n";

    while (true) {
        std::cout << "\nMain Menu:\n";
        std::cout << "----------\n";
        std::cout << "Press 1 to Add and Display Employee Payroll\n";
        std::cout << "Press 2 to Quit\n";

        std::string line;
        if (!readLine("Enter your choice: ", line)) {
            std::cout << "\nInput ended. Goodbye!\n";
            break;
        }

        int choice = 0;
        if (!parseInt(line, choice)) {
            std::cout << "\nInvalid choice. Please enter 1 or 2.\n";
            continue;
        }
        if (choice == 1) {
            std::cout << "\nYou selected: Add and Display Employee Payroll\n";
            if (!addAndDisplayPayroll()) {
                std::cout << "\nInput ended. Goodbye!\n";
                break;
            }
        } else if (choice == 2) {
            std::cout << "\nExiting the program. Thank you for using the Employee "
                         "Payroll System. Goodbye!\n";
            break;
        } else {
            std::cout << "\nInvalid choice. Please enter 1 or 2.\n";
        }
    }

    return 0;
}
