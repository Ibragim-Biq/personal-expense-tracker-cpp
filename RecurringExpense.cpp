#include "RecurringExpense.h"
#include "ExpenseError.h"
#include <iomanip>
#include <iostream>
#include <sstream>

RecurringExpense::RecurringExpense(int id, const std::string& title, double amount,
                                   const std::string& date, int months)
    : Expense(id, title, amount, date), months_(months) {
    if (months_ <= 0) {
        throw ExpenseError("Billing period (months) must be greater than 0.");
    }
}

int RecurringExpense::getMonths() const {
    return months_;
}

double RecurringExpense::monthlyCost() const {
    return amount_ / static_cast<double>(months_);
}

void RecurringExpense::print() const {
    Expense::print();
    std::cout << " | Recurring (Every " << months_ << " mo)"
              << " | Monthly Impact: $" << std::fixed << std::setprecision(2)
              << monthlyCost() << "\n";
}

std::string RecurringExpense::toFileLine() const {
    std::ostringstream out;
    out << "RECURRING|" << id_ << "|" << sanitizePipe(title_) << "|"
        << std::fixed << std::setprecision(2) << amount_ << "|"
        << sanitizePipe(date_) << "|" << months_;
    return out.str();
}