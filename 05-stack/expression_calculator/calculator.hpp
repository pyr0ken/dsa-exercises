#ifndef DSA_EXPRESSION_CALCULATOR_HPP
#define DSA_EXPRESSION_CALCULATOR_HPP

#include "stack.hpp"

#include <cmath>
#include <cstddef>
#include <exception>
#include <ostream>
#include <string>

namespace dsa {

class CalculatorException : public std::exception {
private:
    std::string message_;
public:
    explicit CalculatorException(const std::string& msg)
        : message_("CalculatorException: " + msg) {}
    const char* what() const noexcept override { return message_.c_str(); }
};

enum class TokenKind {
    Number,
    Variable,
    Operator,   // +, -, *, /, %, ^, neg (unary minus)
    LeftParen,
    RightParen
};

struct Token {
    TokenKind kind;
    std::string text;
    double numberValue;

    Token() : kind(TokenKind::Number), text(""), numberValue(0.0) {}
    Token(TokenKind k, const std::string& t, double v = 0.0)
        : kind(k), text(t), numberValue(v) {}
};

class ExpressionCalculator {
private:
    static bool isSpace(char c) {
        return c == ' ' || c == '\t' || c == '\r' || c == '\n';
    }

    static bool isDigit(char c) {
        return c >= '0' && c <= '9';
    }

    static bool isAlpha(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
    }

    static bool isBinaryOp(const std::string& op) {
        return op == "+" || op == "-" || op == "*" || op == "/" || op == "%" || op == "^";
    }

    static bool isUnaryOp(const std::string& op) {
        return op == "neg";
    }

    static int precedence(const std::string& op) {
        if (op == "+" || op == "-") return 1;
        if (op == "*" || op == "/" || op == "%") return 2;
        if (op == "neg") return 3;
        if (op == "^") return 4;
        return 0;
    }

    static bool isRightAssociative(const std::string& op) {
        return op == "^" || op == "neg";
    }

    static double applyBinary(double lhs, double rhs, const std::string& op) {
        if (op == "+") return lhs + rhs;
        if (op == "-") return lhs - rhs;
        if (op == "*") return lhs * rhs;
        if (op == "/") {
            if (std::fabs(rhs) < 1e-15) {
                throw CalculatorException("Division by zero.");
            }
            return lhs / rhs;
        }
        if (op == "%") {
            if (std::fabs(rhs) < 1e-15) {
                throw CalculatorException("Modulo by zero.");
            }
            return std::fmod(lhs, rhs);
        }
        if (op == "^") {
            if (lhs < 0.0 && std::floor(rhs) != rhs) {
                throw CalculatorException("Negative base raised to non-integer exponent.");
            }
            return std::pow(lhs, rhs);
        }
        throw CalculatorException("Unsupported binary operator: " + op);
    }

    static std::string joinTokens(const ArrayList<Token>& tokens) {
        std::string out;
        for (size_t i = 0; i < tokens.size(); ++i) {
            if (i > 0) out += ' ';
            out += tokens[i].text;
        }
        return out;
    }

    static bool tryParseNumber(const std::string& s, double& outVal) {
        if (s.empty()) return false;
        size_t idx = 0;
        if (s[0] == '-' || s[0] == '+') {
            if (s.size() == 1) return false;
            idx = 1;
        }
        bool seenDigit = false;
        bool seenDot = false;
        for (; idx < s.size(); ++idx) {
            if (isDigit(s[idx])) {
                seenDigit = true;
            } else if (s[idx] == '.' && !seenDot) {
                seenDot = true;
            } else {
                return false;
            }
        }
        if (!seenDigit) return false;
        try {
            outVal = std::stod(s);
            return true;
        } catch (...) {
            return false;
        }
    }

    // Tokenize an INFIX expression with full unary minus/plus & syntax validation
    static ArrayList<Token> tokenizeInfix(const std::string& expr) {
        ArrayList<Token> tokens;
        size_t n = expr.size();
        size_t i = 0;
        bool expectOperand = true; // true at start, after '(', or after an operator

        while (i < n) {
            if (isSpace(expr[i])) {
                ++i;
                continue;
            }

            char c = expr[i];

            if (c == '(') {
                if (!expectOperand) {
                    throw CalculatorException("Missing operator before '(' at position " + std::to_string(i) + ".");
                }
                tokens.pushBack(Token(TokenKind::LeftParen, "("));
                ++i;
                expectOperand = true;
                continue;
            }

            if (c == ')') {
                if (expectOperand) {
                    throw CalculatorException("Unexpected ')' at position " + std::to_string(i) + ".");
                }
                tokens.pushBack(Token(TokenKind::RightParen, ")"));
                ++i;
                expectOperand = false;
                continue;
            }

            // Unary + or - when expecting an operand
            if (expectOperand && (c == '+' || c == '-')) {
                bool isNeg = (c == '-');
                ++i;
                while (i < n && isSpace(expr[i])) ++i;
                if (i >= n) {
                    throw CalculatorException("Dangling unary operator at end of expression.");
                }
                // Check if unary sign directly precedes a number literal NOT followed by '^'
                if (isDigit(expr[i]) || expr[i] == '.') {
                    size_t start = i;
                    bool seenDot = false;
                    while (i < n && (isDigit(expr[i]) || (expr[i] == '.' && !seenDot))) {
                        if (expr[i] == '.') seenDot = true;
                        ++i;
                    }
                    // Look ahead to see if '^' follows (in math, -3^2 means -(3^2) = -9)
                    size_t look = i;
                    while (look < n && isSpace(expr[look])) ++look;
                    std::string numStr = expr.substr(start, i - start);
                    double val = 0.0;
                    if (!tryParseNumber(numStr, val)) {
                        throw CalculatorException("Invalid number literal: " + numStr);
                    }
                    if (isNeg && look < n && expr[look] == '^') {
                        tokens.pushBack(Token(TokenKind::Operator, "neg"));
                        tokens.pushBack(Token(TokenKind::Number, numStr, val));
                    } else if (isNeg) {
                        tokens.pushBack(Token(TokenKind::Number, "-" + numStr, -val));
                    } else {
                        tokens.pushBack(Token(TokenKind::Number, numStr, val));
                    }
                    expectOperand = false;
                    continue;
                }
                // Unary minus before '(' or variable or nested unary
                if (isNeg) {
                    tokens.pushBack(Token(TokenKind::Operator, "neg"));
                }
                expectOperand = true;
                continue;
            }

            // Number literal
            if (isDigit(c) || c == '.') {
                if (!expectOperand) {
                    throw CalculatorException("Missing operator before number at position " + std::to_string(i) + ".");
                }
                size_t start = i;
                bool seenDot = false;
                while (i < n && (isDigit(expr[i]) || (expr[i] == '.' && !seenDot))) {
                    if (expr[i] == '.') seenDot = true;
                    ++i;
                }
                std::string numStr = expr.substr(start, i - start);
                double val = 0.0;
                if (!tryParseNumber(numStr, val)) {
                    throw CalculatorException("Invalid number literal: " + numStr);
                }
                tokens.pushBack(Token(TokenKind::Number, numStr, val));
                expectOperand = false;
                continue;
            }

            // Variable / symbolic identifier (supports symbolic conversion like x - y - z*(a+b))
            if (isAlpha(c)) {
                if (!expectOperand) {
                    throw CalculatorException("Missing operator before identifier at position " + std::to_string(i) + ".");
                }
                size_t start = i;
                while (i < n && (isAlpha(expr[i]) || isDigit(expr[i]))) ++i;
                std::string ident = expr.substr(start, i - start);
                tokens.pushBack(Token(TokenKind::Variable, ident));
                expectOperand = false;
                continue;
            }

            // Binary operators
            std::string opStr(1, c);
            if (isBinaryOp(opStr)) {
                if (expectOperand) {
                    throw CalculatorException("Unexpected binary operator '" + opStr + "' at position " + std::to_string(i) + ".");
                }
                tokens.pushBack(Token(TokenKind::Operator, opStr));
                ++i;
                expectOperand = true;
                continue;
            }

            throw CalculatorException(std::string("Invalid character '") + c + "' at position " + std::to_string(i) + ".");
        }

        if (tokens.isEmpty()) {
            throw CalculatorException("Expression is empty.");
        }
        if (expectOperand) {
            throw CalculatorException("Expression ended unexpectedly (missing operand).");
        }
        return tokens;
    }

    // Tokenize space-separated Postfix or Prefix expression
    static ArrayList<Token> tokenizeSpaceSeparated(const std::string& expr) {
        ArrayList<Token> tokens;
        size_t n = expr.size();
        size_t i = 0;

        while (i < n) {
            while (i < n && isSpace(expr[i])) ++i;
            if (i >= n) break;
            size_t start = i;
            while (i < n && !isSpace(expr[i])) ++i;
            std::string tok = expr.substr(start, i - start);

            double val = 0.0;
            if (tryParseNumber(tok, val)) {
                tokens.pushBack(Token(TokenKind::Number, tok, val));
            } else if (isBinaryOp(tok) || isUnaryOp(tok)) {
                tokens.pushBack(Token(TokenKind::Operator, tok));
            } else if (isAlpha(tok[0])) {
                bool validIdent = true;
                for (size_t k = 1; k < tok.size(); ++k) {
                    if (!isAlpha(tok[k]) && !isDigit(tok[k])) {
                        validIdent = false;
                        break;
                    }
                }
                if (!validIdent) {
                    throw CalculatorException("Invalid token: '" + tok + "'.");
                }
                tokens.pushBack(Token(TokenKind::Variable, tok));
            } else {
                throw CalculatorException("Invalid token: '" + tok + "'.");
            }
        }

        if (tokens.isEmpty()) {
            throw CalculatorException("Expression is empty.");
        }
        return tokens;
    }

public:
    // ========================================================================
    // 1. Infix -> Postfix (Shunting-Yard with Custom Stack)
    // ========================================================================
    static ArrayList<Token> infixToPostfixTokens(const std::string& infix, std::ostream* traceOut = nullptr) {
        ArrayList<Token> input = tokenizeInfix(infix);
        ArrayList<Token> output;
        Stack<Token> opStack;

        if (traceOut) {
            *traceOut << "\n[Trace: Infix -> Postfix]\n";
        }

        for (size_t i = 0; i < input.size(); ++i) {
            const Token& tok = input[i];
            if (tok.kind == TokenKind::Number || tok.kind == TokenKind::Variable) {
                output.pushBack(tok);
            } else if (tok.kind == TokenKind::LeftParen) {
                opStack.push(tok);
            } else if (tok.kind == TokenKind::RightParen) {
                bool matched = false;
                while (!opStack.isEmpty()) {
                    Token top = opStack.pop();
                    if (top.kind == TokenKind::LeftParen) {
                        matched = true;
                        break;
                    }
                    output.pushBack(top);
                }
                if (!matched) {
                    throw CalculatorException("Mismatched parentheses: extra ')'.");
                }
            } else if (tok.kind == TokenKind::Operator) {
                if (isUnaryOp(tok.text)) {
                    // Prefix unary operator pushes directly without popping binary operators
                    opStack.push(tok);
                } else {
                    int prec = precedence(tok.text);
                    bool rightAssoc = isRightAssociative(tok.text);
                    while (!opStack.isEmpty() && opStack.peek().kind == TokenKind::Operator) {
                        int topPrec = precedence(opStack.peek().text);
                        if (topPrec > prec || (topPrec == prec && !rightAssoc)) {
                            output.pushBack(opStack.pop());
                        } else {
                            break;
                        }
                    }
                    opStack.push(tok);
                }
            }

            if (traceOut) {
                *traceOut << "  Read '" << tok.text << "' -> Output: " << joinTokens(output) << "\n";
            }
        }

        while (!opStack.isEmpty()) {
            Token top = opStack.pop();
            if (top.kind == TokenKind::LeftParen) {
                throw CalculatorException("Mismatched parentheses: unclosed '('.");
            }
            output.pushBack(top);
        }

        return output;
    }

    static std::string infixToPostfix(const std::string& infix, std::ostream* traceOut = nullptr) {
        return joinTokens(infixToPostfixTokens(infix, traceOut));
    }

    // ========================================================================
    // 2. Infix -> Prefix (Reverse -> Modified Shunting-Yard -> Reverse)
    // ========================================================================
    static ArrayList<Token> infixToPrefixTokens(const std::string& infix, std::ostream* traceOut = nullptr) {
        ArrayList<Token> reversed = tokenizeInfix(infix);
        reversed.reverse();

        // Swap '(' and ')'
        for (size_t i = 0; i < reversed.size(); ++i) {
            if (reversed[i].kind == TokenKind::LeftParen) {
                reversed[i] = Token(TokenKind::RightParen, ")");
            } else if (reversed[i].kind == TokenKind::RightParen) {
                reversed[i] = Token(TokenKind::LeftParen, "(");
            }
        }

        ArrayList<Token> output;
        Stack<Token> opStack;

        for (size_t i = 0; i < reversed.size(); ++i) {
            const Token& tok = reversed[i];
            if (tok.kind == TokenKind::Number || tok.kind == TokenKind::Variable) {
                output.pushBack(tok);
            } else if (tok.kind == TokenKind::LeftParen) {
                opStack.push(tok);
            } else if (tok.kind == TokenKind::RightParen) {
                bool matched = false;
                while (!opStack.isEmpty()) {
                    Token top = opStack.pop();
                    if (top.kind == TokenKind::LeftParen) {
                        matched = true;
                        break;
                    }
                    output.pushBack(top);
                }
                if (!matched) {
                    throw CalculatorException("Mismatched parentheses: unclosed '('.");
                }
            } else if (tok.kind == TokenKind::Operator) {
                int prec = precedence(tok.text);
                bool rightAssoc = isRightAssociative(tok.text);
                while (!opStack.isEmpty() && opStack.peek().kind == TokenKind::Operator) {
                    const std::string& topOp = opStack.peek().text;
                    int topPrec = precedence(topOp);
                    // In reversed scan, a unary 'neg' already finished its operand so it always pops before binary ops
                    if (isUnaryOp(topOp) && !isUnaryOp(tok.text)) {
                        output.pushBack(opStack.pop());
                    } else if (topPrec > prec || (topPrec == prec && rightAssoc && !isUnaryOp(tok.text))) {
                        output.pushBack(opStack.pop());
                    } else {
                        break;
                    }
                }
                opStack.push(tok);
            }
        }

        while (!opStack.isEmpty()) {
            Token top = opStack.pop();
            if (top.kind == TokenKind::LeftParen) {
                throw CalculatorException("Mismatched parentheses: extra ')'.");
            }
            output.pushBack(top);
        }

        output.reverse();
        if (traceOut) {
            *traceOut << "\n[Infix -> Prefix Result]: " << joinTokens(output) << "\n";
        }
        return output;
    }

    static std::string infixToPrefix(const std::string& infix, std::ostream* traceOut = nullptr) {
        return joinTokens(infixToPrefixTokens(infix, traceOut));
    }

    // ========================================================================
    // 3. Evaluate Postfix (Left-to-Right Scan using Custom Stack)
    // ========================================================================
    static double evaluatePostfixTokens(const ArrayList<Token>& tokens) {
        Stack<double> st;
        for (size_t i = 0; i < tokens.size(); ++i) {
            const Token& tok = tokens[i];
            if (tok.kind == TokenKind::Number) {
                st.push(tok.numberValue);
            } else if (tok.kind == TokenKind::Variable) {
                throw CalculatorException(
                    "Cannot numerically evaluate symbolic variable '" + tok.text +
                    "'. Use conversion mode for symbolic expressions."
                );
            } else if (tok.kind == TokenKind::Operator) {
                if (isUnaryOp(tok.text)) {
                    if (st.size() < 1) {
                        throw CalculatorException("Invalid postfix expression: missing operand for 'neg'.");
                    }
                    double a = st.pop();
                    st.push(-a);
                } else {
                    if (st.size() < 2) {
                        throw CalculatorException("Invalid postfix expression: insufficient operands for '" + tok.text + "'.");
                    }
                    double rhs = st.pop(); // First pop is right operand
                    double lhs = st.pop(); // Second pop is left operand
                    st.push(applyBinary(lhs, rhs, tok.text));
                }
            }
        }
        if (st.size() != 1) {
            throw CalculatorException("Invalid postfix expression: leftover operands on stack.");
        }
        return st.pop();
    }

    static double evaluatePostfix(const std::string& postfixExpr) {
        return evaluatePostfixTokens(tokenizeSpaceSeparated(postfixExpr));
    }

    // ========================================================================
    // 4. Evaluate Prefix (Right-to-Left Scan using Custom Stack)
    // ========================================================================
    static double evaluatePrefixTokens(const ArrayList<Token>& tokens) {
        Stack<double> st;
        for (size_t i = tokens.size(); i > 0; --i) {
            const Token& tok = tokens[i - 1];
            if (tok.kind == TokenKind::Number) {
                st.push(tok.numberValue);
            } else if (tok.kind == TokenKind::Variable) {
                throw CalculatorException(
                    "Cannot numerically evaluate symbolic variable '" + tok.text +
                    "'. Use conversion mode for symbolic expressions."
                );
            } else if (tok.kind == TokenKind::Operator) {
                if (isUnaryOp(tok.text)) {
                    if (st.size() < 1) {
                        throw CalculatorException("Invalid prefix expression: missing operand for 'neg'.");
                    }
                    double a = st.pop();
                    st.push(-a);
                } else {
                    if (st.size() < 2) {
                        throw CalculatorException("Invalid prefix expression: insufficient operands for '" + tok.text + "'.");
                    }
                    double lhs = st.pop(); // CRITICAL: First pop is LEFT operand in right-to-left prefix scan!
                    double rhs = st.pop(); // Second pop is RIGHT operand
                    st.push(applyBinary(lhs, rhs, tok.text));
                }
            }
        }
        if (st.size() != 1) {
            throw CalculatorException("Invalid prefix expression: leftover operands on stack.");
        }
        return st.pop();
    }

    static double evaluatePrefix(const std::string& prefixExpr) {
        return evaluatePrefixTokens(tokenizeSpaceSeparated(prefixExpr));
    }

    // ========================================================================
    // 5. Evaluate Infix (Converts via Stack & Evaluates)
    // ========================================================================
    static double evaluateInfix(const std::string& infixExpr) {
        return evaluatePostfixTokens(infixToPostfixTokens(infixExpr));
    }

    // ========================================================================
    // 6. Reverse Conversions: Postfix -> Infix and Prefix -> Infix
    // ========================================================================
    static std::string postfixToInfix(const std::string& postfixExpr) {
        ArrayList<Token> tokens = tokenizeSpaceSeparated(postfixExpr);
        Stack<std::string> st;
        for (size_t i = 0; i < tokens.size(); ++i) {
            const Token& tok = tokens[i];
            if (tok.kind == TokenKind::Number || tok.kind == TokenKind::Variable) {
                st.push(tok.text);
            } else if (isUnaryOp(tok.text)) {
                if (st.size() < 1) throw CalculatorException("Invalid postfix expression for 'neg'.");
                std::string a = st.pop();
                st.push("(-" + a + ")");
            } else {
                if (st.size() < 2) throw CalculatorException("Insufficient operands for '" + tok.text + "'.");
                std::string rhs = st.pop();
                std::string lhs = st.pop();
                st.push("(" + lhs + " " + tok.text + " " + rhs + ")");
            }
        }
        if (st.size() != 1) throw CalculatorException("Malformed postfix expression.");
        return st.pop();
    }

    static std::string prefixToInfix(const std::string& prefixExpr) {
        ArrayList<Token> tokens = tokenizeSpaceSeparated(prefixExpr);
        Stack<std::string> st;
        for (size_t i = tokens.size(); i > 0; --i) {
            const Token& tok = tokens[i - 1];
            if (tok.kind == TokenKind::Number || tok.kind == TokenKind::Variable) {
                st.push(tok.text);
            } else if (isUnaryOp(tok.text)) {
                if (st.size() < 1) throw CalculatorException("Invalid prefix expression for 'neg'.");
                std::string a = st.pop();
                st.push("(-" + a + ")");
            } else {
                if (st.size() < 2) throw CalculatorException("Insufficient operands for '" + tok.text + "'.");
                std::string lhs = st.pop();
                std::string rhs = st.pop();
                st.push("(" + lhs + " " + tok.text + " " + rhs + ")");
            }
        }
        if (st.size() != 1) throw CalculatorException("Malformed prefix expression.");
        return st.pop();
    }
};

} // namespace dsa

#endif // DSA_EXPRESSION_CALCULATOR_HPP
