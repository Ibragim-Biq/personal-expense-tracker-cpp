#ifndef EXPENSE_H
#define EXPENSE_H

#include <string>

/**
 * Abstract base class for different kinds of personal expenses.
 */
class Expense {
protected:
    int id_;
    std::string title_;
    double amount_;
    std::string date_; // Format: YYYY-MM-DD

    /**
     * Replaces '|' characters so saved text lines stay properly split.
     */
    static std::string sanitizePipe(const std::string& text);

public:
    /**
     * Constructs an Expense and validates core fields.
     */
    Expense(int id, const std::string& title, double amount, const std::string& date);

    /**
     * Virtual destructor so deleting derived objects through Expense* is safe.
     */
    virtual ~Expense() = default;

    int getId() const;
    std::string getTitle() const;
    double getAmount() const;
    std::string getDate() const;

    /**
     * Returns how much this expense adds to one month's spending.
     */
    virtual double monthlyCost() const = 0;

    /**
     * Prints this expense to the console.
     */
    virtual void print() const;

    /**
     * Converts this expense into one line for saving to a file.
     */
    virtual std::string toFileLine() const = 0;
};

#endif // EXPENSE_H