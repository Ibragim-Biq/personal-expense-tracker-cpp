# Personal Expense Tracker (C++)

A simple console-based expense tracker built with standard C++ (OOP, exceptions, and file I/O).

## Classes
- `Expense` (abstract base class)
- `DailyExpense` and `RecurringExpense` (derived classes)
- `ExpenseTracker` (manages expenses, monthly budget, and `expenses.txt`)
- `ExpenseError` (custom exception class)

## Compile and Run
Requires C++14 or C++17:

```bash
g++ -std=c++17 ExpenseError.cpp Expense.cpp DailyExpense.cpp RecurringExpense.cpp ExpenseTracker.cpp main.cpp -o tracker
./tracker
