#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string>

// Abstract base class
class Employee {
private:
    int empId;
    std::string name;
    std::string department;
    std::string designation;
    double basicSalary;

public:
    Employee(int id, const std::string& employeeName,
             const std::string& dept, const std::string& desig,
             double salary)
        : empId(id), name(employeeName), department(dept),
          designation(desig), basicSalary(salary) {}

    virtual ~Employee() = default;

    int getId() const { return empId; }
    const std::string& getName() const { return name; }
    const std::string& getDepartment() const { return department; }
    const std::string& getDesignation() const { return designation; }
    double getBasicSalary() const { return basicSalary; }

    void updateDetails(const std::string& employeeName,
                       const std::string& dept,
                       const std::string& desig,
                       double salary) {
        name = employeeName;
        department = dept;
        designation = desig;
        basicSalary = salary;
    }

    // Pure virtual function makes Employee an abstract class.
    virtual void display() const = 0;
};

#endif
