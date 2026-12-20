#include "Calculator.h"
#include "ExprTree.h"
#include "LLStack.h"

#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>
using namespace std;

namespace Calculator {

namespace {
bool isDigitChar(char c) { return isdigit(static_cast<unsigned char>(c)) != 0; }
bool isSpaceChar(char c) { return isspace(static_cast<unsigned char>(c)) != 0; }
} // namespace

// ------------------------------------------------------------------
// token helpers
// ------------------------------------------------------------------

bool isOperator(const string& tok) {
    return tok.size() == 1 && string("+-*/^").find(tok[0]) != string::npos;
}

bool isNumber(const string& tok) {
    size_t i = 0;
    if (i < tok.size() && tok[i] == '-')
        ++i;
    bool hasDigit = false, hasDot = false;
    for (; i < tok.size(); ++i) {
        if (isDigitChar(tok[i]))
            hasDigit = true;
        else if (tok[i] == '.' && !hasDot)
            hasDot = true;
        else
            return false;
    }
    return hasDigit;
}

int precedence(const string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    if (op == "^") return 3;
    return 0;
}

bool isRightAssociative(const string& op) { return op == "^"; }

double applyOp(const string& op, double a, double b) {
    double r = 0.0;
    if (op == "+") r = a + b;
    else if (op == "-") r = a - b;
    else if (op == "*") r = a * b;
    else if (op == "/") {
        if (b == 0.0)
            throw runtime_error("Division by zero");
        r = a / b;
    } else if (op == "^") r = pow(a, b);
    else throw invalid_argument("Unknown operator '" + op + "'");

    if (!isfinite(r))
        throw runtime_error("Math error (result is not a finite number)");
    return r;
}

// Every number may have at most 2 digits before the decimal point (units + tens), e.g. 7, 56, 3.5.
// 100 or more is rejected.
void checkNumberSize(const vector<string>& tokens) {
    for (const string& tok : tokens) {
        if (!isNumber(tok))
            continue;
        size_t i = (tok[0] == '-') ? 1 : 0;
        size_t intDigits = 0;
        while (i < tok.size() && isDigitChar(tok[i])) {
            ++intDigits;
            ++i;
        }
        if (intDigits > kMaxDigits)
            throw invalid_argument("Number '" + tok + "' is too big (max 2 digits, e.g. 56)");
    }
}

string join(const vector<string>& tokens) {
    string out;
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (i) out += ' ';
        out += tokens[i];
    }
    return out;
}

string formatNumber(double v) {
    ostringstream oss;
    oss << setprecision(12) << v;
    return oss.str();
}

// ------------------------------------------------------------------
// tokenizers
// ------------------------------------------------------------------

vector<string> tokenizeInfix(const string& expr) {
    vector<string> out;
    const size_t n = expr.size();
    size_t i = 0;

    // A '-' is a unary minus (part of a number) at the start, after '(' or after an operator.
    auto unaryAllowed = [&]() {
        return out.empty() || out.back() == "(" || isOperator(out.back());
    };

    while (i < n) {
        char c = expr[i];
        if (isSpaceChar(c)) {
            ++i;
            continue;
        }

        bool negativeNumber = (c == '-' && unaryAllowed() && i + 1 < n &&
                               (isDigitChar(expr[i + 1]) || expr[i + 1] == '.'));

        if (isDigitChar(c) || c == '.' || negativeNumber) {
            size_t start = i;
            if (negativeNumber) ++i;
            bool dot = false;
            while (i < n && (isDigitChar(expr[i]) || expr[i] == '.')) {
                if (expr[i] == '.') {
                    if (dot) throw invalid_argument("Invalid number near '" + expr.substr(start, i - start + 1) + "'");
                    dot = true;
                }
                ++i;
            }
            string num = expr.substr(start, i - start);
            if (!isNumber(num))
                throw invalid_argument("Invalid number '" + num + "'");
            out.push_back(num);
        } else if (c == '(' || c == ')' || isOperator(string(1, c))) {
            out.push_back(string(1, c));
            ++i;
        } else {
            throw invalid_argument(string("Invalid character '") + c + "'");
        }
    }
    return out;
}

vector<string> tokenizeSpaced(const string& expr) {
    vector<string> out;
    istringstream iss(expr);
    string tok;
    while (iss >> tok)
        out.push_back(tok);
    return out;
}

// ------------------------------------------------------------------
// conversions
// ------------------------------------------------------------------

// Shunting-yard algorithm.
vector<string> infixToPostfix(const vector<string>& tokens) {
    vector<string> out;
    LLStack<string> ops;
    bool expectOperand = true;

    for (const string& tok : tokens) {
        if (isNumber(tok)) {
            if (!expectOperand)
                throw invalid_argument("Missing operator before '" + tok + "'");
            out.push_back(tok);
            expectOperand = false;
        } else if (tok == "(") {
            if (!expectOperand)
                throw invalid_argument("Missing operator before '('");
            ops.push(tok);
        } else if (tok == ")") {
            if (expectOperand)
                throw invalid_argument("Missing operand before ')'");
            bool found = false;
            while (!ops.empty()) {
                string t = ops.top();
                ops.pop();
                if (t == "(") {
                    found = true;
                    break;
                }
                out.push_back(t);
            }
            if (!found)
                throw invalid_argument("Mismatched parentheses");
        } else if (isOperator(tok)) {
            if (expectOperand)
                throw invalid_argument("Missing operand before operator '" + tok + "'");
            const int pc = precedence(tok);
            while (!ops.empty() && ops.top() != "(") {
                const int pt = precedence(ops.top());
                if (pt > pc || (pt == pc && !isRightAssociative(tok))) {
                    out.push_back(ops.top());
                    ops.pop();
                } else
                    break;
            }
            ops.push(tok);
            expectOperand = true;
        } else {
            throw invalid_argument("Unknown token '" + tok + "'");
        }
    }

    if (expectOperand)
        throw invalid_argument("Expression is empty or incomplete");

    while (!ops.empty()) {
        string t = ops.top();
        ops.pop();
        if (t == "(")
            throw invalid_argument("Mismatched parentheses");
        out.push_back(t);
    }
    return out;
}

// Scan the prefix expression right-to-left, keeping a stack of postfix sub-expressions.
vector<string> prefixToPostfix(const vector<string>& tokens) {
    LLStack<vector<string>> st;

    for (size_t i = tokens.size(); i-- > 0;) {
        const string& tok = tokens[i];
        if (isNumber(tok)) {
            st.push(vector<string>{tok});
        } else if (isOperator(tok)) {
            if (st.size() < 2)
                throw invalid_argument("Not enough operands for operator '" + tok + "'");
            vector<string> first = st.top();   // left operand
            st.pop();
            vector<string> second = st.top();  // right operand
            st.pop();
            first.insert(first.end(), second.begin(), second.end());
            first.push_back(tok);
            st.push(first);
        } else {
            throw invalid_argument("Unknown token '" + tok + "'");
        }
    }

    if (st.size() != 1)
        throw invalid_argument(st.empty() ? "Expression is empty"
                                                 : "Too many operands (missing operator)");
    return st.top();
}

double evaluatePostfix(const vector<string>& postfix) {
    LLStack<double> st;
    for (const string& tok : postfix) {
        if (isNumber(tok)) {
            st.push(stod(tok));
        } else if (isOperator(tok)) {
            if (st.size() < 2)
                throw invalid_argument("Not enough operands for operator '" + tok + "'");
            double b = st.top();
            st.pop();
            double a = st.top();
            st.pop();
            st.push(applyOp(tok, a, b));
        } else {
            throw invalid_argument("Unknown token '" + tok + "'");
        }
    }
    if (st.size() != 1)
        throw invalid_argument(st.empty() ? "Expression is empty"
                                                 : "Too many operands (missing operator)");
    return st.top();
}

// ------------------------------------------------------------------
// main entry point
// ------------------------------------------------------------------

CalcResult calculate(const string& expr, Notation mode, ExprTree& tree) {
    vector<string> postfix;

    switch (mode) {
    case Notation::Infix: {
        const vector<string> toks = tokenizeInfix(expr);
        checkNumberSize(toks);
        postfix = infixToPostfix(toks);
        break;
    }
    case Notation::Postfix:
        postfix = tokenizeSpaced(expr);   // validated when the tree is built
        checkNumberSize(postfix);
        break;
    case Notation::Prefix: {
        const vector<string> toks = tokenizeSpaced(expr);
        checkNumberSize(toks);
        postfix = prefixToPostfix(toks);
        break;
    }
    }

    tree.buildFromPostfix(postfix);       // throws if postfix is malformed

    CalcResult r;
    r.postfix = join(tree.postorder());
    r.prefix = join(tree.preorder());
    r.infix = tree.toInfix();
    r.value = evaluatePostfix(postfix);
    return r;
}

} // namespace Calculator
