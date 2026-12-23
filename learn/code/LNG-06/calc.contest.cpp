// LNG-06.03 Example 2, contest version: catch division by zero before the switch.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region calc]
    long long a, b;
    char op;
    cin >> a >> op >> b;
    if ((op == '/' || op == '%') && b == 0) {
        cout << "DIVISION BY ZERO\n";
        return 0;
    }
    switch (op) {
        case '+': cout << a + b << "\n"; break;
        case '-': cout << a - b << "\n"; break;
        case '*': cout << a * b << "\n"; break;
        case '/': cout << a / b << "\n"; break;
        case '%': cout << a % b << "\n"; break;
        default: cout << "UNKNOWN OPERATOR\n";
    }
    // [endregion]
}
