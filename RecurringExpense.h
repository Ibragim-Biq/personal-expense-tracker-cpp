#ifndef RECURRING_EXPENSE_H
#define RECURRING_EXPENSE_H

#include "Expense.h"
#include <string>

/**
 * Represents an expense spread across a set number of billing months.
 */
class RecurringExpense : public Expense {
private:
    int months_;

public:
    RecurringExpense(int id, const std::string& title, double amount,
                     const std::string& date, int months);

    int getMonths() const;
    double monthlyCost() const override;
    void print() const override;
    std::string toFileLine() const override;
};

#endif // RECURRING_EXPENSE_H