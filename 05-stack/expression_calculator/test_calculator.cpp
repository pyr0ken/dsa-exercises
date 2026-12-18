#include "calculator.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <string>

using namespace dsa;

static void assertNear(double actual, double expected, const char* label) {
    if (std::fabs(actual - expected) > 1e-9) {
        std::cerr << "FAILED [" << label << "]: expected " << expected
                  << ", got " << actual << "\n";
        std::abort();
    }
}

template <typename Fn>
static void expectError(Fn fn, const char* label) {
    bool threw = false;
    try {
        fn();
    } catch (const std::exception&) {
        threw = true;
    }
    if (!threw) {
        std::cerr << "FAILED expected error for: " << label << "\n";
        std::abort();
    }
}

static void checkInfixEndToEnd(const std::string& infix,
                               const std::string& expectedPost,
                               const std::string& expectedPre,
                               double expectedVal) {
    std::string post = ExpressionCalculator::infixToPostfix(infix);
    std::string pre  = ExpressionCalculator::infixToPrefix(infix);
    if (post != expectedPost) {
        std::cerr << "POSTFIX MISMATCH for [" << infix << "]: expected '"
                  << expectedPost << "', got '" << post << "'\n";
        std::abort();
    }
    if (pre != expectedPre) {
        std::cerr << "PREFIX MISMATCH for [" << infix << "]: expected '"
                  << expectedPre << "', got '" << pre << "'\n";
        std::abort();
    }
    double valPost = ExpressionCalculator::evaluatePostfix(post);
    double valPre  = ExpressionCalculator::evaluatePrefix(pre);
    assertNear(valPost, expectedVal, ("postfix eval: " + infix).c_str());
    assertNear(valPre,  expectedVal, ("prefix eval: " + infix).c_str());
}

int main() {
    // 1. Symbolic conversions (including Mashreghi Ch5 Q7!)
    assert(ExpressionCalculator::infixToPostfix("x - y - z * (a + b)") == "x y - z a b + * -");
    assert(ExpressionCalculator::infixToPrefix("x - y - z * (a + b)")  == "- - x y * z + a b");
    assert(ExpressionCalculator::infixToPostfix("a + b * c ^ d ^ e")   == "a b c d e ^ ^ * +");
    assert(ExpressionCalculator::infixToPrefix("a + b * c ^ d ^ e")    == "+ a * b ^ c ^ d e");

    // 2. Numeric end-to-end (Infix -> Postfix & Prefix -> Both Evaluate Identically!)
    checkInfixEndToEnd("3 + 4 * 2", "3 4 2 * +", "+ 3 * 4 2", 11.0);
    checkInfixEndToEnd("(10 - 3) - 2 * (4 + 5)", "10 3 - 2 4 5 + * -", "- - 10 3 * 2 + 4 5", -11.0);
    checkInfixEndToEnd("10 - 3 - 2", "10 3 - 2 -", "- - 10 3 2", 5.0);                // Left-associative '-'
    checkInfixEndToEnd("24 / 6 / 2", "24 6 / 2 /", "/ / 24 6 2", 2.0);                // Left-associative '/'
    checkInfixEndToEnd("2 ^ 3 ^ 2", "2 3 2 ^ ^", "^ 2 ^ 3 2", 512.0);                 // Right-associative '^'
    checkInfixEndToEnd("(2 ^ 3) ^ 2", "2 3 ^ 2 ^", "^ ^ 2 3 2", 64.0);
    checkInfixEndToEnd("17 % 5 + 2.5 * 4", "17 5 % 2.5 4 * +", "+ % 17 5 * 2.5 4", 12.0);

    // 3. Unary minus & negative numbers
    checkInfixEndToEnd("-5 + 3", "-5 3 +", "+ -5 3", -2.0);
    checkInfixEndToEnd("2 * -3", "2 -3 *", "* 2 -3", -6.0);
    checkInfixEndToEnd("(-4 + 2) * -3", "-4 2 + -3 *", "* + -4 2 -3", 6.0);
    checkInfixEndToEnd("-(3 + 4)", "3 4 + neg", "neg + 3 4", -7.0);
    checkInfixEndToEnd("-3 ^ 2", "3 2 ^ neg", "neg ^ 3 2", -9.0);
    checkInfixEndToEnd("(-3) ^ 2", "-3 2 ^", "^ -3 2", 9.0);
    checkInfixEndToEnd("2 ^ -3", "2 -3 ^", "^ 2 -3", 0.125);
    checkInfixEndToEnd("2 ^ -(1 + 2)", "2 1 2 + neg ^", "^ 2 neg + 1 2", 0.125);

    // 4. Direct Postfix / Prefix evaluation & reverse conversion
    assertNear(ExpressionCalculator::evaluatePostfix("10 2 3 4 + * -"), -4.0, "direct postfix");
    assertNear(ExpressionCalculator::evaluatePrefix("- - 10 3 * 2 + 4 5"), -11.0, "direct prefix");
    assert(ExpressionCalculator::postfixToInfix("x y - z a b + * -") == "((x - y) - (z * (a + b)))");
    assert(ExpressionCalculator::prefixToInfix("- - x y * z + a b")  == "((x - y) - (z * (a + b)))");

    // 5. Error & Exception handling
    expectError([] { ExpressionCalculator::evaluateInfix(""); }, "empty");
    expectError([] { ExpressionCalculator::evaluateInfix("   "); }, "whitespace only");
    expectError([] { ExpressionCalculator::evaluateInfix("10 / 0"); }, "div by zero");
    expectError([] { ExpressionCalculator::evaluateInfix("10 % 0"); }, "mod by zero");
    expectError([] { ExpressionCalculator::evaluateInfix("(1 + 2"); }, "unclosed paren");
    expectError([] { ExpressionCalculator::evaluateInfix("1 + 2)"); }, "extra closing paren");
    expectError([] { ExpressionCalculator::evaluateInfix("1 + * 2"); }, "double operator");
    expectError([] { ExpressionCalculator::evaluateInfix("1 2 +"); }, "missing operator in infix");
    expectError([] { ExpressionCalculator::evaluateInfix("1 + @"); }, "invalid character");
    expectError([] { ExpressionCalculator::evaluateInfix("x + 1"); }, "symbolic eval");
    expectError([] { ExpressionCalculator::evaluatePostfix("1 +"); }, "bad postfix");
    expectError([] { ExpressionCalculator::evaluatePrefix("+ 1"); }, "bad prefix");

    std::cout << "All Expression Calculator unit tests PASSED!\n";
    return 0;
}
