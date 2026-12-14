#ifndef EXPENSE_TRACKER_H
#define EXPENSE_TRACKER_H

#include "Expense.h"
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

/**
 * Main manager class that handles expenses, budget tracking, file I/O, and the menu.
 */
class ExpenseTracker {
private:
    std::string fileName_;
    double monthlyBudget_;
    int nextId_;
    std::vector<std::unique_ptr<Expense>> expenses_;

    static std::vector<std::string> splitLine(const std::string& line);
    static int parseInt(const std::string& text, const std::string& fieldName);
    static double parseDouble(const std::string& text, const std::string& fieldName);
    static std::unique_ptr<Expense> parseExpenseLine(const std::string& line);
    void refreshNextId();

    void printMenu() const;
    void handleAddDaily();
    void handleAddRecurring();
    void handleDeleteById();
    void handleSearchByTitle() const;
    void handleUpdateBudget();

public:
    ExpenseTracker(const std::string& fileName, double monthlyBudget = 1200.0);

    std::size_t count() const;
    double getMonthlyBudget() const;
    void setMonthlyBudget(double budget);

    void loadFromFile();
    void saveToFile() const;

    void addExpense(std::unique_ptr<Expense> expense);
    void removeExpenseById(int id);
    double totalMonthlyCost() const;
    void displayAll() const;
    void displaySummary() const;

    /**
     * Runs the interactive console menu until the user exits.
     */
    void run();
};

#endif // EXPENSE_TRACKER_H