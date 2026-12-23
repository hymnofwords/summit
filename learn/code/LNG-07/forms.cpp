#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;  // Try 3, then 0. Here 0 <= n <= 1000000.

    int a = 0;
    for (int i = 0; i < n; ++i) {
        ++a;
    }

    int b = 0;
    while (b < n) {
        ++b;
    }

    int c = 0;
    do {
        ++c;
    } while (c < n);

    cout << a << ' ' << b << ' ' << c << '\n';
}
