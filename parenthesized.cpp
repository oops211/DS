#include <iostream>
#include <stack>
#include <string>
using namespace std;

// Function to check whether expression is balanced
bool isBalanced(string exp) {
    stack<char> s;

    for (char ch : exp) {
        if (ch == '(' || ch == '{' || ch == '[') {
            s.push(ch); // push opening brackets
        } 
        else if (ch == ')' || ch == '}' || ch == ']') {
            if (s.empty())
                return false; // no matching opening bracket

            char top = s.top();
            s.pop();

            // check matching pairs
            if ((ch == ')' && top != '(') ||
                (ch == '}' && top != '{') ||
                (ch == ']' && top != '['))
                return false;
        }
    }

    // If stack is empty, all brackets are balanced
    return s.empty();
}

int main() {
    string expression;
    cout << "Enter an expression: ";
    cin >> expression;

    if (isBalanced(expression))
        cout << "Expression is well parenthesized ✅" << endl;
    else
        cout << "Expression is NOT well parenthesized ❌" << endl;

    return 0;
}
