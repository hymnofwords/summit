// LNG-06.03 Braces give the variable its own block, so no case can jump into it.
#include <bits/stdc++.h>
using namespace std;
int main() {
    char op = '*';
    long long a = 6, b = 7;
    // [region fixed]
    switch (op) {
        case '+': {
            long long sum = a + b;
            cout << sum << "\n";
            break;
        }
        case '*':
            cout << a * b << "\n";
            break;
    }
    // [endregion]
}
