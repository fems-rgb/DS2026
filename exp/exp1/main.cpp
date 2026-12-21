// 实验一：表达式计算器
// 用两个栈（操作数栈和运算符栈）计算中缀表达式，支持小数、括号和一元正负号
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <cctype>
#include "mystl/stack.h"

using std::string;

// 保存一次求值的结果：是否成功、数值、错误原因
struct EvalResult {
    bool ok;
    double value;
    string error;
};

// 返回运算符的优先级，数字越大越优先
int priority(char op) {
    if (op == 'u') return 3;              // 一元负号
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    if (op == '(') return 0;
    return -1;
}

// 从操作数栈弹出数据，按运算符 op 计算后再压回栈中
bool applyOperator(Stack<double>& numbers, char op, string& error) {
    if (op == 'u') {                       // 一元负号只需要一个操作数
        if (numbers.size() < 1) { error = "缺操作数"; return false; }
        double a = numbers.pop();
        numbers.push(-a);
        return true;
    }
    if (numbers.size() < 2) { error = "缺操作数"; return false; }
    double b = numbers.pop();              // 右操作数
    double a = numbers.pop();              // 左操作数
    if (op == '+') numbers.push(a + b);
    else if (op == '-') numbers.push(a - b);
    else if (op == '*') numbers.push(a * b);
    else if (op == '/') {
        if (b == 0) { error = "除零错误"; return false; }
        numbers.push(a / b);
    }
    return true;
}

// 对一整条中缀表达式求值
EvalResult evaluateExpression(const string& expr) {
    Stack<double> numbers;                 // 操作数栈
    Stack<char> operators;                 // 运算符栈
    bool prevIsOperand = false;            // 上一个记号是不是操作数或右括号
    int i = 0;
    int n = (int)expr.size();

    while (i < n) {
        char c = expr[i];
        if (c == ' ' || c == '\t' || c == '\r') { i++; continue; }

        // 如果是数字，就读出一个完整的数（可以带小数点）
        if (isdigit((unsigned char)c) || c == '.') {
            int j = i;
            while (j < n && (isdigit((unsigned char)expr[j]) || expr[j] == '.')) j++;
            string token = expr.substr(i, j - i);
            char* endp = 0;
            double value = strtod(token.c_str(), &endp);
            if (endp != token.c_str() + token.size()) {
                EvalResult r; r.ok = false; r.value = 0; r.error = "非法字符"; return r;
            }
            numbers.push(value);
            prevIsOperand = true;
            i = j;
            continue;
        }

        // 左括号直接进运算符栈
        if (c == '(') {
            operators.push('(');
            prevIsOperand = false;
            i++;
            continue;
        }

        // 右括号：一直归约到遇到左括号为止
        if (c == ')') {
            bool found = false;
            while (!operators.empty()) {
                char op = operators.pop();
                if (op == '(') { found = true; break; }
                string error;
                if (!applyOperator(numbers, op, error)) {
                    EvalResult r; r.ok = false; r.value = 0; r.error = error; return r;
                }
            }
            if (!found) {
                EvalResult r; r.ok = false; r.value = 0; r.error = "括号不匹配"; return r;
            }
            prevIsOperand = true;
            i++;
            continue;
        }

        // 加减乘除
        if (c == '+' || c == '-' || c == '*' || c == '/') {
            // 如果前面不是操作数，这就是一元正负号
            if ((c == '+' || c == '-') && !prevIsOperand) {
                if (c == '+') { i++; continue; }
                operators.push('u');
                i++;
                continue;
            }
            // 把优先级不低于当前运算符的先算掉（同级从左往右）
            while (!operators.empty()) {
                char top = operators.top();
                if (top == '(') break;
                if (priority(top) >= priority(c)) {
                    operators.pop();
                    string error;
                    if (!applyOperator(numbers, top, error)) {
                        EvalResult r; r.ok = false; r.value = 0; r.error = error; return r;
                    }
                } else {
                    break;
                }
            }
            operators.push(c);
            prevIsOperand = false;
            i++;
            continue;
        }

        // 其它字符都不认识
        EvalResult r; r.ok = false; r.value = 0; r.error = "非法字符"; return r;
    }

    // 表达式结束，把剩下的运算符全部算掉
    while (!operators.empty()) {
        char op = operators.pop();
        if (op == '(') {
            EvalResult r; r.ok = false; r.value = 0; r.error = "括号不匹配"; return r;
        }
        string error;
        if (!applyOperator(numbers, op, error)) {
            EvalResult r; r.ok = false; r.value = 0; r.error = error; return r;
        }
    }

    // 最后操作数栈应该只剩一个数
    if (numbers.size() == 0) { EvalResult r; r.ok = false; r.value = 0; r.error = "空表达式"; return r; }
    if (numbers.size() > 1) { EvalResult r; r.ok = false; r.value = 0; r.error = "缺运算符"; return r; }

    EvalResult r; r.ok = true; r.value = numbers.pop(); r.error = ""; return r;
}

// 处理一行表达式并输出结果
void processLine(const string& line) {
    EvalResult r = evaluateExpression(line);
    char buffer[128];
    if (r.ok) {
        snprintf(buffer, sizeof(buffer), "%g", r.value);
        std::cout << line << " = " << buffer << "\n";
    } else {
        std::cout << line << " => " << r.error << "\n";
    }
}

int main(int argc, char** argv) {
    string path = (argc >= 2) ? argv[1] : string("exp/exp1/data/expressions.txt");
    std::ifstream fin(path.c_str());
    string line;

    if (fin.is_open()) {
        while (std::getline(fin, line)) {
            if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
            processLine(line);
        }
    } else {
        // 读不到文件就从标准输入逐行读
        while (std::getline(std::cin, line)) {
            if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
            processLine(line);
        }
    }
    return 0;
}
