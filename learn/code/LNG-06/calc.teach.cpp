// LNG-06.03 Example 2: a small calculator, one switch on the operator.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region calc]
    long long a, b;
    char op;
    cin >> a >> op >> b;               // "7 / 2" or "7/2": >> skips spaces
    switch (op) {
        case '+':
            cout << a + b << "\n";
            break;
        case '-':
            cout << a - b << "\n";
            break;
        case '*':
            cout << a * b << "\n";
            break;
        case '/':
        case '%':                      // both need b != 0
            if (b == 0) {
                cout << "DIVISION BY ZERO\n";
            } else if (op == '/') {
                cout << a / b << "\n";
            } else {
                cout << a % b << "\n";
            }
            break;
        default:
            cout << "UNKNOWN OPERATOR\n";
    }
    // [endregion]
}
