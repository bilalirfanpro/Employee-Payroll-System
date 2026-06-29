#include <iostream>
using namespace std;

struct Employee {
    int id;
    char name[50];
    double hourly_rate;
    double hours_worked;
    double overtime_hours;
    double overtime_salary;
    double allowance;  
    double tax_deduction; 
};

double calculateSalary(double hourly_rate, double hours_worked, double overtime_salary, double allowance, double tax_deduction) {
    double gross_salary = (hourly_rate * hours_worked) + overtime_salary + allowance;
    double net_salary = gross_salary - tax_deduction; // Calculate net salary
    return net_salary;
}

void addAndDisplayPayroll() {
    char addMore;
    do {
        Employee emp;

        cout << "\nAdding a New Employee Payroll:\n";
        cout << "-------------------------------\n";
        cout << "Enter Employee ID: ";
        cin >> emp.id;
        cout << "Enter Employee Name (single word): ";
        cin >> emp.name; // No getline, assuming single word names
        cout << "Enter Hourly Salary Of Work: $";
        cin >> emp.hourly_rate;
        cout << "Enter Hours Worked: ";
        cin >> emp.hours_worked;
        cout << "Enter Overtime Hours: ";
        cin >> emp.overtime_hours;
        cout << "Enter Overtime Salary Per Hour: $";
        cin >> emp.overtime_salary;
        cout << "Enter Allowance: $";
        cin >> emp.allowance;
        cout << "Enter Tax Deduction: $";
        cin >> emp.tax_deduction;

        double overtime_total = emp.overtime_salary * emp.overtime_hours;
        double net_salary = calculateSalary(emp.hourly_rate, emp.hours_worked, overtime_total, emp.allowance, emp.tax_deduction);
        double total_hours = emp.hours_worked + emp.overtime_hours;

        cout << "\nPayroll Details:\n";
        cout << "----------------\n";
        cout << "ID: " << emp.id << "\n";
        cout << "Name: " << emp.name << "\n";
        cout << "Hourly Rate: $" << emp.hourly_rate << "\n";
        cout << "Hours Worked: " << emp.hours_worked << "\n";
        cout << "Overtime Hours: " << emp.overtime_hours << "\n";
        cout << "Total Hours Worked: " << total_hours << "\n";
        cout << "Overtime Total Salary: $" << overtime_total << "\n";
        cout << "Allowance: $" << emp.allowance << "\n";
        cout << "Tax Deduction: $" << emp.tax_deduction << "\n";
        cout << "Net Salary: $" << net_salary << "\n\n";

        cout << "Do you want to add and display another employee's payroll? (y/n): ";
        cin >> addMore;
    } while (addMore == 'y' || addMore == 'Y');
}

int main() {
    cout << "\nWelcome to the Employee Payroll System\n";
    cout << "========================================\n";
    cout << "This program helps calculate employee salaries based on hourly rates, overtime, allowances, and tax deductions.\n";

    int choice;
    do {
        cout << "\nMain Menu:\n";
        cout << "----------\n";
        cout << "Press 1 to Add and Display Employee Payroll\n";
        cout << "Press 2 to Quit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "\nYou selected: Add and Display Employee Payroll\n";
            addAndDisplayPayroll();
        } else if (choice == 2) {
            cout << "\nExiting the program. Thank you for using the Employee Payroll System. Goodbye!\n";
        } else {
            cout << "\nInvalid choice. Please enter a valid option.\n";
        }
    } while (choice != 2);
    
    return 0;
}

