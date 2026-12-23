// LNG-05.01 The five operators on 17 and 5.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region basics]
    int a = 17, b = 5;
    cout << a + b << " " << a - b << " " << a * b << "\n";
    cout << a / b << " rest " << a % b << "\n";
    cout << -a + b << "\n";
    cout << (a / b) * b + a % b << "\n";
    // [endregion]
}
