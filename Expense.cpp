#include "Expense.h"
#include "ExpenseError.h"
#include <iomanip>
#include <iostream>

Expense::Expense(int id, const std::string& title, double amount, const std::string& date)
    : id_(id), title_(title), amount_(amount), date_(date) {
    if (id_ <= 0) {
        throw ExpenseError("Expense ID must be greater than 0.");
    }
    if (title_.empty()) {
        throw ExpenseError("Expense title cannot be empty.");
    }
    if (amount_ < 0.0) {
        throw ExpenseError("Expense amount cannot be negative.");
    }
    if (date_.size() != 10 || date_[4] != '-' || date_[7] != '-') {
        throw ExpenseError("Date must use the YYYY-MM-DD format.");
    }
}

std::string Expense::sanitizePipe(const std::string& text) {
    std::string clean;
    clean.reserve(text.size());
    for (char ch : text) {
        if (ch == '|') {
            clean += '/';
        } else if (ch == '\n' || ch == '\r') {
            clean += ' ';
        } else {
            clean += ch;
        }
    }
    return clean;
}

int Expense::getId() const {
    return id_;
}

std::string Expense::getTitle() const {
    return title_;
}

double Expense::getAmount() const {
    return amount_;
}

std::string Expense::getDate() const {
    return date_;
}

void Expense::print() const {
    std::cout << "#" << id_ << " | " << title_
              << " | $" << std::fixed << std::setprecision(2) << amount_
              << " | " << date_;
}