#include "DailyExpense.h"
#include "ExpenseError.h"
#include <iomanip>
#include <iostream>
#include <sstream>

DailyExpense::DailyExpense(int id, const std::string& title, double amount,
                           const std::string& date, const std::string& category)
    : Expense(id, title, amount, date), category_(category) {
    if (category_.empty()) {
        throw ExpenseError("Daily expense category cannot be empty.");
    }
}

std::string DailyExpense::getCategory() const {
    return category_;
}

double DailyExpense::monthlyCost() const {
    return amount_;
}

void DailyExpense::print() const {
    Expense::print();
    std::cout << " | Daily (" << category_ << ")"
              << " | Monthly Impact: $" << std::fixed << std::setprecision(2)
              << monthlyCost() << "\n";
}

std::string DailyExpense::toFileLine() const {
    std::ostringstream out;
    out << "DAILY|" << id_ << "|" << sanitizePipe(title_) << "|"
        << std::fixed << std::setprecision(2) << amount_ << "|"
        << sanitizePipe(date_) << "|" << sanitizePipe(category_);
    return out.str();
}