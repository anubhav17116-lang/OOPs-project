#include "Payroll.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>

using namespace std;

class PayrollSystem {
private:
    vector<Payroll> employees;

    int findEmployee(int id) const {
        for (size_t i = 0; i < employees.size(); ++i) {
            if (employees[i].getId() == id) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    void saveRecords() const {
        ofstream file("employees.txt");

        if (!file) {
            cout << "Error: Could not open employees.txt for saving.\n";
            return;
        }

        for (const Payroll& employee : employees) {
            employee.saveToFile(file);
        }
    }

    void loadRecords() {
        ifstream file("employees.txt");

        // The file is created the first time records are saved.
        if (!file) {
            return;
        }

        int id;
        string name, department, designation;
        double salary, hra, da, ta, otherAllowance;
        double pf, tax, otherDeduction;

        while (file >> id
                    >> quoted(name)
                    >> quoted(department)
                    >> quoted(designation)
                    >> salary
                    >> hra >> da >> ta >> otherAllowance
                    >> pf >> tax >> otherDeduction) {
            employees.emplace_back(
                id, name, department, designation, salary,
                hra, da, ta, otherAllowance, pf, tax, otherDeduction
            );
        }
    }

    static bool readNonNegativeAmount(const string& prompt, double& value) {
        cout << prompt;
        if (!(cin >> value) || value < 0) {
            cout << "Please enter a valid non-negative amount.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return false;
        }
        return true;
    }

public:
    PayrollSystem() {
        loadRecords();
    }

    void addEmployee() {
        int id;
        string name, department, designation;
        double salary;

        cout << "\nEnter employee ID: ";
        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        if (findEmployee(id) != -1) {
            cout << "An employee with this ID already exists.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter employee name: ";
        getline(cin, name);
        cout << "Enter department: ";
        getline(cin, department);
        cout << "Enter designation: ";
        getline(cin, designation);

        if (!readNonNegativeAmount("Enter basic salary: ", salary) || salary <= 0) {
            cout << "Basic salary must be greater than zero.\n";
            return;
        }

        employees.emplace_back(id, name, department, designation, salary);
        saveRecords();
        cout << "Employee added successfully.\n";
    }

    void displayEmployees() const {
        if (employees.empty()) {
            cout << "No employee records found.\n";
            return;
        }

        for (const Payroll& employee : employees) {
            employee.display();
            cout << "-------------------------------------\n";
        }
    }

    void searchEmployee() const {
        int id;
        cout << "Enter employee ID to search: ";
        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        int index = findEmployee(id);
        if (index == -1) {
            cout << "Employee not found.\n";
        } else {
            employees[index].display();
        }
    }

    void updateEmployee() {
        int id;
        cout << "Enter employee ID to update: ";
        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        int index = findEmployee(id);
        if (index == -1) {
            cout << "Employee not found.\n";
            return;
        }

        string name, department, designation;
        double salary;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter new name: ";
        getline(cin, name);
        cout << "Enter new department: ";
        getline(cin, department);
        cout << "Enter new designation: ";
        getline(cin, designation);

        if (!readNonNegativeAmount("Enter new basic salary: ", salary) || salary <= 0) {
            cout << "Basic salary must be greater than zero.\n";
            return;
        }

        employees[index].updateDetails(name, department, designation, salary);
        saveRecords();
        cout << "Employee updated successfully.\n";
    }

    void deleteEmployee() {
        int id;
        cout << "Enter employee ID to delete: ";
        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        int index = findEmployee(id);
        if (index == -1) {
            cout << "Employee not found.\n";
            return;
        }

        employees.erase(employees.begin() + index);
        saveRecords();
        cout << "Employee deleted successfully.\n";
    }

    void manageAllowances() {
        int id;
        cout << "Enter employee ID: ";
        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        int index = findEmployee(id);
        if (index == -1) {
            cout << "Employee not found.\n";
            return;
        }

        employees[index].calculateAllowances();
        saveRecords();
    }

    void manageDeductions() {
        int id;
        cout << "Enter employee ID: ";
        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        int index = findEmployee(id);
        if (index == -1) {
            cout << "Employee not found.\n";
            return;
        }

        employees[index].calculateDeductions();
        saveRecords();
    }

    void generatePayslip() const {
        int id, month, year;

        cout << "Enter employee ID: ";
        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        int index = findEmployee(id);
        if (index == -1) {
            cout << "Employee not found.\n";
            return;
        }

        cout << "Enter month (1-12): ";
        if (!(cin >> month) || month < 1 || month > 12) {
            cout << "Invalid month.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cout << "Enter year: ";
        if (!(cin >> year) || year < 2000) {
            cout << "Invalid year.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        employees[index].generatePayslip(month, year);
    }

    void menu() {
        int choice = 0;

        do {
            cout << "\n===== EMPLOYEE PAYROLL MANAGEMENT SYSTEM =====\n"
                 << "1. Add employee\n"
                 << "2. Display all employees\n"
                 << "3. Search employee\n"
                 << "4. Update employee\n"
                 << "5. Delete employee\n"
                 << "6. Calculate salary allowances\n"
                 << "7. Calculate salary deductions\n"
                 << "8. Generate monthly payslip\n"
                 << "9. Exit\n"
                 << "Enter your choice: ";

            if (!(cin >> choice)) {
                cout << "Please enter a number from 1 to 9.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            switch (choice) {
                case 1: addEmployee(); break;
                case 2: displayEmployees(); break;
                case 3: searchEmployee(); break;
                case 4: updateEmployee(); break;
                case 5: deleteEmployee(); break;
                case 6: manageAllowances(); break;
                case 7: manageDeductions(); break;
                case 8: generatePayslip(); break;
                case 9: cout << "Thank you for using the Payroll System.\n"; break;
                default: cout << "Invalid choice. Please try again.\n";
            }
        } while (choice != 9);
    }
};

int main() {
    PayrollSystem system;
    system.menu();
    return 0;
}
