#include "ExpenseError.h"

ExpenseError::ExpenseError(const std::string& message)
    : message_(message) {}

const char* ExpenseError::what() const noexcept {
    return message_.c_str();
}