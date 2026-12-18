#include "calculator.hpp"

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace dsa;

static void printMenu() {
    std::cout << "\n=== Stack Expression Calculator (Infix / Postfix / Prefix) ===\n"
              << "1) Full Infix Analysis (Convert to Postfix & Prefix + Evaluate)\n"
              << "2) Convert Infix -> Postfix (supports variables & stack trace)\n"
              << "3) Convert Infix -> Prefix  (supports variables)\n"
              << "4) Evaluate Postfix expression (space-separated)\n"
              << "5) Evaluate Prefix expression  (space-separated)\n"
              << "6) Convert Postfix -> Infix\n"
              << "7) Convert Prefix  -> Infix\n"
              << "0) Exit\n"
              << "Select option: ";
}

static std::string readLinePrompt(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

int main() {
    std::cout << std::setprecision(10);
    int choice = -1;

    while (true) {
        printMenu();
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Error: Invalid menu choice.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 0) break;

        try {
            if (choice == 1) {
                std::string expr = readLinePrompt("Enter Infix expression (e.g. (10 - 3) - 2 * (4 + 5)): ");
                std::string post = ExpressionCalculator::infixToPostfix(expr);
                std::string pre  = ExpressionCalculator::infixToPrefix(expr);
                double valPost = ExpressionCalculator::evaluatePostfix(post);
                double valPre  = ExpressionCalculator::evaluatePrefix(pre);

                std::cout << "  Infix   : " << expr << "\n"
                          << "  Postfix : " << post << "\n"
                          << "  Prefix  : " << pre << "\n"
                          << "  Result (via Postfix) : " << valPost << "\n"
                          << "  Result (via Prefix)  : " << valPre << "\n";
            } else if (choice == 2) {
                std::string expr = readLinePrompt("Enter Infix expression (e.g. x - y - z * (a + b)): ");
                std::string post = ExpressionCalculator::infixToPostfix(expr, &std::cout);
                std::cout << "  Postfix : " << post << "\n";
            } else if (choice == 3) {
                std::string expr = readLinePrompt("Enter Infix expression: ");
                std::string pre = ExpressionCalculator::infixToPrefix(expr);
                std::cout << "  Prefix  : " << pre << "\n";
            } else if (choice == 4) {
                std::string expr = readLinePrompt("Enter Postfix (space-separated, e.g. 10 3 - 2 4 5 + * -): ");
                double val = ExpressionCalculator::evaluatePostfix(expr);
                std::cout << "  Result  : " << val << "\n";
            } else if (choice == 5) {
                std::string expr = readLinePrompt("Enter Prefix (space-separated, e.g. - - 10 3 * 2 + 4 5): ");
                double val = ExpressionCalculator::evaluatePrefix(expr);
                std::cout << "  Result  : " << val << "\n";
            } else if (choice == 6) {
                std::string expr = readLinePrompt("Enter Postfix (space-separated): ");
                std::cout << "  Infix   : " << ExpressionCalculator::postfixToInfix(expr) << "\n";
            } else if (choice == 7) {
                std::string expr = readLinePrompt("Enter Prefix (space-separated): ");
                std::cout << "  Infix   : " << ExpressionCalculator::prefixToInfix(expr) << "\n";
            } else {
                std::cerr << "Unknown option.\n";
            }
        } catch (const std::exception& ex) {
            std::cerr << ex.what() << "\n";
        }
    }

    return 0;
}
