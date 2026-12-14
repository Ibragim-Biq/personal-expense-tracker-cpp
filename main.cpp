
#include "ExpenseError.h"
#include "ExpenseTracker.h"
#include <iostream>

int main() {
    try {
        ExpenseTracker tracker("expenses.txt", 1200.0);
        tracker.run();
    } catch (const ExpenseError& err) {
        std::cerr << "Startup failed: " << err.what() << "\n";
        return 1;
    }
    return 0;
}