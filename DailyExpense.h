#ifndef DAILY_EXPENSE_H
#define DAILY_EXPENSE_H

#include "Expense.h"
#include <string>

/**
 * Represents a one-time or everyday expense with a category.
 */
class DailyExpense : public Expense {
private:
    std::string category_;

public:
    DailyExpense(int id, const std::string& title, double amount,
                 const std::string& date, const std::string& category);

    std::string getCategory() const;
    double monthlyCost() const override;
    void print() const override;
    std::string toFileLine() const override;
};

#endif // DAILY_EXPENSE_H