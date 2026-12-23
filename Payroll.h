#ifndef PAYROLL_H
#define PAYROLL_H

#include "Employee.h"
#include <fstream>

// Derived class: Payroll inherits Employee.
class Payroll : public Employee {
private:
    double hra;
    double da;
    double ta;
    double otherAllowance;

    double pf;
    double tax;
    double otherDeduction;

public:
    Payroll(int id, const std::string& name,
            const std::string& department,
            const std::string& designation,
            double basicSalary,
            double h = 0.0, double d = 0.0,
            double t = 0.0, double otherA = 0.0,
            double p = 0.0, double tx = 0.0,
            double otherD = 0.0);

    void calculateAllowances();
    void calculateDeductions();

    double calculateGrossSalary() const;
    double calculateTotalDeductions() const;
    double calculateNetSalary() const;

    // Function overloading
    double calculateNetSalary(double bonus) const;

    // Runtime polymorphism: overrides Employee::display().
    void display() const override;

    void generatePayslip(int month, int year) const;
    void saveToFile(std::ofstream& file) const;
};

#endif
