#include "ExpenseTracker.h"
#include "DailyExpense.h"
#include "ExpenseError.h"
#include "RecurringExpense.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

namespace {

void clearBadInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int promptInt(const std::string& label) {
    while (true) {
        std::cout << label;
        int value = 0;
        if (std::cin >> value) {
            clearBadInput();
            return value;
        }
        std::cout << "Please enter a valid whole number.\n";
        clearBadInput();
    }
}

double promptDouble(const std::string& label) {
    while (true) {
        std::cout << label;
        double value = 0.0;
        if (std::cin >> value) {
            clearBadInput();
            return value;
        }
        std::cout << "Please enter a valid number.\n";
        clearBadInput();
    }
}

std::string promptLine(const std::string& label) {
    std::cout << label;
    std::string text;
    std::getline(std::cin, text);
    return text;
}

std::string lowerText(std::string s) {
    for (char& ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return s;
}

} // namespace

ExpenseTracker::ExpenseTracker(const std::string& fileName, double monthlyBudget)
    : fileName_(fileName), monthlyBudget_(monthlyBudget), nextId_(1) {
    if (fileName_.empty()) {
        throw ExpenseError("File name cannot be empty.");
    }
    setMonthlyBudget(monthlyBudget);
}

std::size_t ExpenseTracker::count() const {
    return expenses_.size();
}

double ExpenseTracker::getMonthlyBudget() const {
    return monthlyBudget_;
}

void ExpenseTracker::setMonthlyBudget(double budget) {
    if (budget <= 0.0) {
        throw ExpenseError("Monthly budget must be greater than 0.");
    }
    monthlyBudget_ = budget;
}

std::vector<std::string> ExpenseTracker::splitLine(const std::string& line) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string piece;
    while (std::getline(ss, piece, '|')) {
        tokens.push_back(piece);
    }
    return tokens;
}

int ExpenseTracker::parseInt(const std::string& text, const std::string& fieldName) {
    try {
        std::size_t pos = 0;
        int val = std::stoi(text, &pos);
        if (pos != text.size()) {
            throw ExpenseError("Invalid integer format in '" + fieldName + "'.");
        }
        return val;
    } catch (const ExpenseError&) {
        throw;
    } catch (...) {
        throw ExpenseError("Could not read integer in '" + fieldName + "'.");
    }
}

double ExpenseTracker::parseDouble(const std::string& text, const std::string& fieldName) {
    try {
        std::size_t pos = 0;
        double val = std::stod(text, &pos);
        if (pos != text.size()) {
            throw ExpenseError("Invalid decimal format in '" + fieldName + "'.");
        }
        return val;
    } catch (const ExpenseError&) {
        throw;
    } catch (...) {
        throw ExpenseError("Could not read decimal in '" + fieldName + "'.");
    }
}

std::unique_ptr<Expense> ExpenseTracker::parseExpenseLine(const std::string& line) {
    std::vector<std::string> parts = splitLine(line);
    if (parts.size() < 6) {
        throw ExpenseError("Malformed line in file: " + line);
    }

    const std::string& kind = parts[0];
    int id = parseInt(parts[1], "id");
    const std::string& title = parts[2];
    double amount = parseDouble(parts[3], "amount");
    const std::string& date = parts[4];

    if (kind == "DAILY") {
        return std::make_unique<DailyExpense>(id, title, amount, date, parts[5]);
    }
    if (kind == "RECURRING") {
        int months = parseInt(parts[5], "months");
        return std::make_unique<RecurringExpense>(id, title, amount, date, months);
    }

    throw ExpenseError("Unknown expense type in file: " + kind);
}

void ExpenseTracker::refreshNextId() {
    int maxId = 0;
    for (const auto& item : expenses_) {
        if (item && item->getId() > maxId) {
            maxId = item->getId();
        }
    }
    nextId_ = maxId + 1;
}

void ExpenseTracker::loadFromFile() {
    std::ifstream in(fileName_);
    if (!in.is_open()) {
        // Create a fresh database file on first launch
        std::ofstream create(fileName_);
        if (!create.is_open()) {
            throw ExpenseError("Cannot open or create file: " + fileName_);
        }
        expenses_.clear();
        nextId_ = 1;
        return;
    }

    std::vector<std::unique_ptr<Expense>> loaded;
    std::string line;
    int lineNum = 0;

    while (std::getline(in, line)) {
        ++lineNum;
        if (line.empty()) {
            continue;
        }
        try {
            loaded.push_back(parseExpenseLine(line));
        } catch (const ExpenseError& err) {
            throw ExpenseError("Line " + std::to_string(lineNum) + ": " + err.what());
        }
    }

    expenses_ = std::move(loaded);
    refreshNextId();
}

void ExpenseTracker::saveToFile() const {
    std::ofstream out(fileName_, std::ios::trunc);
    if (!out.is_open()) {
        throw ExpenseError("Cannot write to file: " + fileName_);
    }

    for (const auto& item : expenses_) {
        if (item) {
            out << item->toFileLine() << "\n";
        }
    }

    if (!out.good()) {
        throw ExpenseError("Failed while writing records to: " + fileName_);
    }
}

void ExpenseTracker::addExpense(std::unique_ptr<Expense> expense) {
    if (!expense) {
        throw ExpenseError("Cannot add a null expense.");
    }
    expenses_.push_back(std::move(expense));
    refreshNextId();
}

void ExpenseTracker::removeExpenseById(int id) {
    auto it = std::find_if(expenses_.begin(), expenses_.end(),
                           [id](const std::unique_ptr<Expense>& ptr) {
                               return ptr && ptr->getId() == id;
                           });
    if (it == expenses_.end()) {
        throw ExpenseError("No expense found with ID #" + std::to_string(id) + ".");
    }
    expenses_.erase(it);
    refreshNextId();
}

double ExpenseTracker::totalMonthlyCost() const {
    double total = 0.0;
    for (const auto& item : expenses_) {
        if (item) {
            total += item->monthlyCost();
        }
    }
    return total;
}

void ExpenseTracker::displayAll() const {
    if (expenses_.empty()) {
        std::cout << "\nNo expenses saved yet.\n";
        return;
    }
    std::cout << "\n--- Saved Expenses (" << expenses_.size() << ") ---\n";
    for (const auto& item : expenses_) {
        if (item) {
            item->print();
        }
    }
}

void ExpenseTracker::displaySummary() const {
    double spent = totalMonthlyCost();
    double diff = monthlyBudget_ - spent;

    std::cout << "\n=== Monthly Budget Summary ===\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Monthly Budget : $" << monthlyBudget_ << "\n";
    std::cout << "Monthly Impact : $" << spent << "\n";
    if (diff >= 0.0) {
        std::cout << "Remaining      : $" << diff << "\n";
    } else {
        std::cout << "Over Budget By : $" << (-diff) << "\n";
    }
}

void ExpenseTracker::printMenu() const {
    std::cout << "\n=============================\n"
              << "   Personal Expense Tracker\n"
              << "=============================\n"
              << "1. Add Daily Expense\n"
              << "2. Add Recurring Expense\n"
              << "3. View All Expenses\n"
              << "4. Search Expenses by Title\n"
              << "5. Delete Expense by ID\n"
              << "6. View Budget Summary\n"
              << "7. Change Monthly Budget\n"
              << "8. Save & Exit\n"
              << "Choose an option: ";
}

void ExpenseTracker::handleAddDaily() {
    std::string title = promptLine("Title: ");
    double amount = promptDouble("Amount ($): ");
    std::string date = promptLine("Date (YYYY-MM-DD): ");
    std::string category = promptLine("Category (e.g., Food, Bus): ");

    auto item = std::make_unique<DailyExpense>(nextId_, title, amount, date, category);
    addExpense(std::move(item));
    saveToFile();
    std::cout << "Daily expense added and saved.\n";
}

void ExpenseTracker::handleAddRecurring() {
    std::string title = promptLine("Title: ");
    double amount = promptDouble("Total Amount ($): ");
    std::string date = promptLine("Start Date (YYYY-MM-DD): ");
    int months = promptInt("Billing Cycle in Months (e.g., 1 or 12): ");

    auto item = std::make_unique<RecurringExpense>(nextId_, title, amount, date, months);
    addExpense(std::move(item));
    saveToFile();
    std::cout << "Recurring expense added and saved.\n";
}

void ExpenseTracker::handleDeleteById() {
    int id = promptInt("Enter ID to delete: ");
    removeExpenseById(id);
    saveToFile();
    std::cout << "Deleted expense #" << id << ".\n";
}

void ExpenseTracker::handleSearchByTitle() const {
    std::string query = lowerText(promptLine("Search title keyword: "));
    int found = 0;
    std::cout << "\n--- Matching Expenses ---\n";
    for (const auto& item : expenses_) {
        if (item && lowerText(item->getTitle()).find(query) != std::string::npos) {
            item->print();
            ++found;
        }
    }
    if (found == 0) {
        std::cout << "No matching expenses found.\n";
    }
}

void ExpenseTracker::handleUpdateBudget() {
    double newBudget = promptDouble("Enter new monthly budget ($): ");
    setMonthlyBudget(newBudget);
    std::cout << "Monthly budget updated to $" << std::fixed << std::setprecision(2)
              << monthlyBudget_ << ".\n";
}

void ExpenseTracker::run() {
    try {
        loadFromFile();
        std::cout << "Loaded " << expenses_.size() << " expense(s) from " << fileName_ << ".\n";
    } catch (const ExpenseError& err) {
        std::cerr << "[Load Warning] " << err.what() << "\n";
    }

    bool active = true;
    while (active) {
        printMenu();
        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cout << "Enter a number from 1 to 8.\n";
            clearBadInput();
            continue;
        }
        clearBadInput();

        try {
            switch (choice) {
                case 1:
                    handleAddDaily();
                    break;
                case 2:
                    handleAddRecurring();
                    break;
                case 3:
                    displayAll();
                    break;
                case 4:
                    handleSearchByTitle();
                    break;
                case 5:
                    handleDeleteById();
                    break;
                case 6:
                    displaySummary();
                    break;
                case 7:
                    handleUpdateBudget();
                    break;
                case 8:
                    saveToFile();
                    std::cout << "Saved to " << fileName_ << ". Goodbye!\n";
                    active = false;
                    break;
                default:
                    std::cout << "Invalid choice. Pick 1 through 8.\n";
                    break;
            }
        } catch (const ExpenseError& err) {
            std::cerr << "[Error] " << err.what() << "\n";
        } catch (const std::exception& err) {
            std::cerr << "[System Error] " << err.what() << "\n";
        }
    }
}