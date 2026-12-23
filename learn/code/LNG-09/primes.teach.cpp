#include <iostream>
using namespace std;

// [region prime]
bool isPrime(long long x) {
    if (x < 2) return false;
    if (x == 2) return true;
    if (x % 2 == 0) return false;
    for (long long d = 3; d <= x / d; d += 2) {
        if (x % d == 0) return false;
    }
    return true;
}
// [endregion]

int main() {
    int q;
    cin >> q;
    while (q--) {
        long long x;
        cin >> x;
        cout << (isPrime(x) ? "YES" : "NO") << '\n';
    }
}
