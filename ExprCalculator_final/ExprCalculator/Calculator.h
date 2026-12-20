#pragma once

#include <string>
#include <vector>
using namespace std;

class ExprTree;

enum class Notation { Infix = 0, Postfix = 1, Prefix = 2 };

struct CalcResult {
    string infix;
    string postfix;
    string prefix;
    double value = 0.0;
};

// All the calculation logic lives in Calculator.cpp (no Qt dependency).
namespace Calculator {

// ---- token helpers ----
bool isOperator(const string& tok);          // + - * / ^
bool isNumber(const string& tok);            // 12, 3.5, -7
int precedence(const string& op);
bool isRightAssociative(const string& op);   // only ^
double applyOp(const string& op, double a, double b);

vector<string> tokenizeInfix(const string& expr);   // "3+4*2" -> 3 + 4 * 2
vector<string> tokenizeSpaced(const string& expr);  // split by whitespace

// ---- conversions / evaluation (stack based) ----
vector<string> infixToPostfix(const vector<string>& tokens);
vector<string> prefixToPostfix(const vector<string>& tokens);
double evaluatePostfix(const vector<string>& postfix);

// ---- main entry point used by the GUI ----
// Parses expr in the given notation, fills the tree, and returns all 3 notations + value.
// Throws exception (invalid_argument / runtime_error) on bad input.
CalcResult calculate(const string& expr, Notation mode, ExprTree& tree);

constexpr size_t kMaxDigits = 2;                     // max digits before the decimal point
void checkNumberSize(const vector<string>& tokens);  // throws if a number has more than kMaxDigits digits

string join(const vector<string>& tokens);
string formatNumber(double v);

} // namespace Calculator
