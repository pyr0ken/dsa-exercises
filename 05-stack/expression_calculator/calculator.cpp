#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * @brief Minimal dynamic array-based Stack.
 */
template <typename T>
class Stack {
private:
    T* data_;
    std::size_t capacity_;
    std::size_t top_;

    void grow() {
        const std::size_t newCap = (capacity_ == 0) ? 16 : capacity_ * 2;
        T* newData = new T[newCap];
        for (std::size_t i = 0; i < top_; ++i) {
            newData[i] = data_[i];
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCap;
    }

public:
    Stack() : data_(nullptr), capacity_(0), top_(0) {}
    ~Stack() { delete[] data_; }

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T& item) {
        if (top_ == capacity_) {
            grow();
        }
        data_[top_++] = item;
    }

    T pop() {
        if (empty()) {
            throw std::underflow_error("Stack underflow.");
        }
        return data_[--top_];
    }

    const T& peek() const {
        if (empty()) {
            throw std::underflow_error("Stack is empty.");
        }
        return data_[top_ - 1];
    }

    bool empty() const { return top_ == 0; }
    std::size_t size() const { return top_; }
};

bool isOperator(const std::string& tok) {
    return tok == "+" || tok == "-" || tok == "*" || tok == "/" || tok == "^";
}

bool isNumber(const std::string& tok) {
    if (tok.empty()) return false;
    std::size_t start = (tok[0] == '-' && tok.size() > 1) ? 1 : 0;
    bool hasDigit = false;
    bool hasDot = false;
    for (std::size_t i = start; i < tok.size(); ++i) {
        if (std::isdigit(static_cast<unsigned char>(tok[i]))) {
            hasDigit = true;
        } else if (tok[i] == '.' && !hasDot) {
            hasDot = true;
        } else {
            return false;
        }
    }
    return hasDigit;
}

bool isOperand(const std::string& tok) {
    return !tok.empty() && !isOperator(tok) && tok != "(" && tok != ")";
}

int precedence(const std::string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    if (op == "^") return 3;
    return 0;
}

bool isRightAssociative(const std::string& op) {
    return op == "^";
}

double applyOperator(double lhs, double rhs, const std::string& op) {
    if (op == "+") return lhs + rhs;
    if (op == "-") return lhs - rhs;
    if (op == "*") return lhs * rhs;
    if (op == "/") {
        if (rhs == 0.0) {
            throw std::runtime_error("Division by zero.");
        }
        return lhs / rhs;
    }
    if (op == "^") return std::pow(lhs, rhs);
    throw std::invalid_argument("Unsupported operator: " + op);
}

/**
 * @brief Splits an infix expression into validated tokens (numbers, variables,
 *        operators, and parentheses).
 */
std::vector<std::string> tokenize(const std::string& expr) {
    std::vector<std::string> tokens;
    bool expectOperand = true;
    int parenBalance = 0;

    std::size_t i = 0;
    while (i < expr.size()) {
        const unsigned char ch = static_cast<unsigned char>(expr[i]);
        if (std::isspace(ch)) {
            ++i;
            continue;
        }

        // Handle unary minus before a number (e.g. -5 or (-3.2)) or at start/after '('
        if (expr[i] == '-' && expectOperand) {
            if (i + 1 < expr.size() &&
                (std::isdigit(static_cast<unsigned char>(expr[i + 1])) || expr[i + 1] == '.')) {
                std::size_t start = i++;
                bool hasDot = false;
                bool hasDigit = false;
                while (i < expr.size() &&
                       (std::isdigit(static_cast<unsigned char>(expr[i])) || expr[i] == '.')) {
                    if (expr[i] == '.') {
                        if (hasDot) throw std::invalid_argument("Invalid number format.");
                        hasDot = true;
                    } else {
                        hasDigit = true;
                    }
                    ++i;
                }
                if (!hasDigit) throw std::invalid_argument("Invalid lone decimal point.");
                tokens.push_back(expr.substr(start, i - start));
                expectOperand = false;
                continue;
            }
            if (i + 1 < expr.size() && expr[i + 1] == '(' &&
                (tokens.empty() || tokens.back() == "(")) {
                tokens.push_back("0");
                tokens.push_back("-");
                ++i;
                expectOperand = true;
                continue;
            }
            throw std::invalid_argument("Invalid unary '-' placement.");
        }

        if (std::isdigit(ch) || expr[i] == '.') {
            if (!expectOperand) {
                throw std::invalid_argument("Missing operator before number.");
            }
            std::size_t start = i;
            bool hasDot = false;
            bool hasDigit = false;
            while (i < expr.size() &&
                   (std::isdigit(static_cast<unsigned char>(expr[i])) || expr[i] == '.')) {
                if (expr[i] == '.') {
                    if (hasDot) throw std::invalid_argument("Invalid number format.");
                    hasDot = true;
                } else {
                    hasDigit = true;
                }
                ++i;
            }
            if (!hasDigit) throw std::invalid_argument("Invalid lone decimal point.");
            tokens.push_back(expr.substr(start, i - start));
            expectOperand = false;
        } else if (std::isalpha(ch)) {
            if (!expectOperand) {
                throw std::invalid_argument("Missing operator before variable.");
            }
            std::size_t start = i;
            while (i < expr.size() && std::isalnum(static_cast<unsigned char>(expr[i]))) {
                ++i;
            }
            tokens.push_back(expr.substr(start, i - start));
            expectOperand = false;
        } else if (expr[i] == '(') {
            if (!expectOperand) {
                throw std::invalid_argument("Missing operator before '('.");
            }
            tokens.push_back("(");
            ++parenBalance;
            ++i;
        } else if (expr[i] == ')') {
            if (expectOperand || parenBalance == 0) {
                throw std::invalid_argument("Mismatched or empty parentheses.");
            }
            tokens.push_back(")");
            --parenBalance;
            ++i;
            expectOperand = false;
        } else {
            std::string op(1, expr[i]);
            if (!isOperator(op)) {
                throw std::invalid_argument("Invalid character: '" + op + "'.");
            }
            if (expectOperand) {
                throw std::invalid_argument("Unexpected operator '" + op + "'.");
            }
            tokens.push_back(op);
            ++i;
            expectOperand = true;
        }
    }

    if (tokens.empty()) {
        throw std::invalid_argument("Expression is empty.");
    }
    if (parenBalance != 0) {
        throw std::invalid_argument("Unclosed parenthesis.");
    }
    if (expectOperand) {
        throw std::invalid_argument("Expression cannot end with an operator.");
    }
    return tokens;
}

/**
 * @brief Converts Infix tokens to Postfix using the Shunting-Yard algorithm.
 */
std::vector<std::string> infixToPostfix(const std::vector<std::string>& infix) {
    std::vector<std::string> output;
    Stack<std::string> ops;

    for (const std::string& tok : infix) {
        if (isOperand(tok)) {
            output.push_back(tok);
        } else if (tok == "(") {
            ops.push(tok);
        } else if (tok == ")") {
            while (!ops.empty() && ops.peek() != "(") {
                output.push_back(ops.pop());
            }
            if (ops.empty()) {
                throw std::invalid_argument("Mismatched parentheses.");
            }
            ops.pop();
        } else {
            while (!ops.empty() && ops.peek() != "(") {
                const std::string& top = ops.peek();
                if (precedence(top) > precedence(tok) ||
                    (precedence(top) == precedence(tok) && !isRightAssociative(tok))) {
                    output.push_back(ops.pop());
                } else {
                    break;
                }
            }
            ops.push(tok);
        }
    }

    while (!ops.empty()) {
        if (ops.peek() == "(") {
            throw std::invalid_argument("Mismatched parentheses.");
        }
        output.push_back(ops.pop());
    }
    return output;
}

/**
 * @brief Converts Infix tokens to Prefix by reversing, applying modified
 *        Shunting-Yard (flipped associativity), and reversing the result.
 */
std::vector<std::string> infixToPrefix(const std::vector<std::string>& infix) {
    std::vector<std::string> reversed(infix.rbegin(), infix.rend());
    for (std::string& tok : reversed) {
        if (tok == "(") tok = ")";
        else if (tok == ")") tok = "(";
    }

    std::vector<std::string> output;
    Stack<std::string> ops;

    for (const std::string& tok : reversed) {
        if (isOperand(tok)) {
            output.push_back(tok);
        } else if (tok == "(") {
            ops.push(tok);
        } else if (tok == ")") {
            while (!ops.empty() && ops.peek() != "(") {
                output.push_back(ops.pop());
            }
            if (ops.empty()) {
                throw std::invalid_argument("Mismatched parentheses.");
            }
            ops.pop();
        } else {
            while (!ops.empty() && ops.peek() != "(") {
                const std::string& top = ops.peek();
                if (precedence(top) > precedence(tok) ||
                    (precedence(top) == precedence(tok) && isRightAssociative(tok))) {
                    output.push_back(ops.pop());
                } else {
                    break;
                }
            }
            ops.push(tok);
        }
    }

    while (!ops.empty()) {
        output.push_back(ops.pop());
    }
    std::reverse(output.begin(), output.end());
    return output;
}

double evaluatePostfix(const std::vector<std::string>& postfix) {
    Stack<double> st;
    for (const std::string& tok : postfix) {
        if (isNumber(tok)) {
            st.push(std::stod(tok));
        } else if (isOperator(tok)) {
            if (st.size() < 2) {
                throw std::invalid_argument("Invalid postfix expression.");
            }
            const double rhs = st.pop();
            const double lhs = st.pop();
            st.push(applyOperator(lhs, rhs, tok));
        } else {
            throw std::invalid_argument("Cannot evaluate variable '" + tok + "'.");
        }
    }
    if (st.size() != 1) {
        throw std::invalid_argument("Malformed postfix expression.");
    }
    return st.pop();
}

double evaluatePrefix(const std::vector<std::string>& prefix) {
    Stack<double> st;
    for (std::size_t i = prefix.size(); i > 0; --i) {
        const std::string& tok = prefix[i - 1];
        if (isNumber(tok)) {
            st.push(std::stod(tok));
        } else if (isOperator(tok)) {
            if (st.size() < 2) {
                throw std::invalid_argument("Invalid prefix expression.");
            }
            const double lhs = st.pop();
            const double rhs = st.pop();
            st.push(applyOperator(lhs, rhs, tok));
        } else {
            throw std::invalid_argument("Cannot evaluate variable '" + tok + "'.");
        }
    }
    if (st.size() != 1) {
        throw std::invalid_argument("Malformed prefix expression.");
    }
    return st.pop();
}

std::string joinTokens(const std::vector<std::string>& tokens) {
    std::string result;
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        if (i > 0) result += ' ';
        result += tokens[i];
    }
    return result;
}

bool isNumericExpression(const std::vector<std::string>& tokens) {
    for (const std::string& tok : tokens) {
        if (isOperand(tok) && !isNumber(tok)) {
            return false;
        }
    }
    return true;
}

int main() {
    std::cout << "Expression Calculator (Infix -> Postfix / Prefix)\n";
    std::cout << "Enter an infix expression (or 'exit' to quit):\n";

    std::string line;
    while (true) {
        std::cout << "\n> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        if (line == "exit" || line == "quit" || line == "q") {
            break;
        }
        if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }

        try {
            const auto tokens = tokenize(line);
            const auto postfix = infixToPostfix(tokens);
            const auto prefix = infixToPrefix(tokens);

            std::cout << "Postfix : " << joinTokens(postfix) << "\n";
            std::cout << "Prefix  : " << joinTokens(prefix) << "\n";

            if (isNumericExpression(tokens)) {
                const double postVal = evaluatePostfix(postfix);
                const double preVal = evaluatePrefix(prefix);
                std::cout << "Result (Postfix): " << postVal << "\n";
                std::cout << "Result (Prefix) : " << preVal << "\n";
            } else {
                std::cout << "Result  : (symbolic expression — numeric evaluation skipped)\n";
            }
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\n";
        }
    }

    return 0;
}
