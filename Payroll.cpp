#include "Payroll.h"

#include <iomanip>
#include <iostream>

using namespace std;

Payroll::Payroll(int id, const string& name,
                 const string& department,
                 const string& designation,
                 double basicSalary,
                 double h, double d, double t,
                 double otherA, double p, double tx,
                 double otherD)
    : Employee(id, name, department, designation, basicSalary),
      hra(h), da(d), ta(t), otherAllowance(otherA),
      pf(p), tax(tx), otherDeduction(otherD) {}

void Payroll::calculateAllowances() {
    cout << "Enter HRA: ";
    cin >> hra;
    cout << "Enter DA: ";
    cin >> da;
    cout << "Enter TA: ";
    cin >> ta;
    cout << "Enter other allowances: ";
    cin >> otherAllowance;
    cout << "Allowances updated successfully.\n";
}

void Payroll::calculateDeductions() {
    cout << "Enter PF: ";
    cin >> pf;
    cout << "Enter tax: ";
    cin >> tax;
    cout << "Enter other deductions: ";
    cin >> otherDeduction;
    cout << "Deductions updated successfully.\n";
}

double Payroll::calculateGrossSalary() const {
    return getBasicSalary() + hra + da + ta + otherAllowance;
}

double Payroll::calculateTotalDeductions() const {
    return pf + tax + otherDeduction;
}

double Payroll::calculateNetSalary() const {
    return calculateGrossSalary() - calculateTotalDeductions();
}

double Payroll::calculateNetSalary(double bonus) const {
    return calculateNetSalary() + bonus;
}

void Payroll::display() const {
    cout << fixed << setprecision(2);
    cout << "\nEmployee ID: " << getId()
         << "\nName: " << getName()
         << "\nDepartment: " << getDepartment()
         << "\nDesignation: " << getDesignation()
         << "\nBasic Salary: Rs. " << getBasicSalary() << '\n';
}

void Payroll::generatePayslip(int month, int year) const {
    cout << fixed << setprecision(2);
    cout << "\n========== MONTHLY PAYSLIP ==========\n";
    cout << "Month: " << month << "\nYear: " << year << '\n';

    display();

    cout << "\n---------- ALLOWANCES ----------\n"
         << "HRA: Rs. " << hra << '\n'
         << "DA: Rs. " << da << '\n'
         << "TA: Rs. " << ta << '\n'
         << "Other allowances: Rs. " << otherAllowance << '\n'
         << "Gross salary: Rs. " << calculateGrossSalary() << '\n';

    cout << "\n---------- DEDUCTIONS ----------\n"
         << "PF: Rs. " << pf << '\n'
         << "Tax: Rs. " << tax << '\n'
         << "Other deductions: Rs. " << otherDeduction << '\n'
         << "Total deductions: Rs. " << calculateTotalDeductions() << '\n';

    cout << "\nNET SALARY: Rs. " << calculateNetSalary()
         << "\n=====================================\n";
}

void Payroll::saveToFile(ofstream& file) const {
    // quoted() preserves spaces in names, departments and designations.
    file << getId() << ' '
         << quoted(getName()) << ' '
         << quoted(getDepartment()) << ' '
         << quoted(getDesignation()) << ' '
         << getBasicSalary() << ' '
         << hra << ' ' << da << ' ' << ta << ' '
         << otherAllowance << ' ' << pf << ' '
         << tax << ' ' << otherDeduction << '\n';
}
