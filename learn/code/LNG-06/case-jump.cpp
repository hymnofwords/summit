// LNG-06.03 A case that jumps past the making of a variable. Does not compile.
#include <bits/stdc++.h>
using namespace std;
int main() {
    char op = '*';
    long long a = 6, b = 7;
    switch (op) {
        case '+':
            long long sum = a + b;
            cout << sum << "\n";
            break;
        case '*':
            cout << a * b << "\n";
            break;
    }
}
