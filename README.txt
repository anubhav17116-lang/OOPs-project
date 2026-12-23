EMPLOYEE PAYROLL MANAGEMENT SYSTEM (C++)

Files:
  Employee.h  - Abstract Employee base class
  Payroll.h   - Payroll derived class declaration
  Payroll.cpp - Payroll function definitions
  main.cpp    - Menu, employee management, and main()

Compile from this folder in the VS Code terminal:
  g++ -std=c++14 main.cpp Payroll.cpp -o Payroll.exe

Run on Windows PowerShell:
  .\Payroll.exe

The program creates/uses employees.txt in the current working directory.
Keep all four source files in the same folder.

Modules:
  1. Add, display, search, update, and delete employee records
  2. Enter salary allowances and calculate gross salary
  3. Enter deductions and calculate net salary
  4. Generate a monthly payslip

Note:
  Allowance and deduction amounts are user-entered academic examples.
  This program stores the latest employee/payroll data, not separate
  historical salary snapshots for each month.
