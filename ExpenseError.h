#ifndef EXPENSE_ERROR_H
#define EXPENSE_ERROR_H

#include <exception>
#include <string>

/**
 * Custom exception class for expense validation, parsing, and file errors.
 */
class ExpenseError : public std::exception {
private:
    std::string message_;

public:
    /**
     * Creates an ExpenseError with a clear message.
     */
    explicit ExpenseError(const std::string& message);

    /**
     * Returns the error message as a C-string.
     */
    const char* what() const noexcept override;
};

#endif // EXPENSE_ERROR_H