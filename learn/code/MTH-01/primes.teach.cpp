#include <iostream>
using namespace std;

bool isPrime(long long n) {
    if (n < 2) return false;
    for (long long x = 2; x * x <= n; ++x)
        if (n % x == 0) return false;
    return true;
}

long long smallestFactor(long long n) {
    for (long long x = 2; x * x <= n; ++x)
        if (n % x == 0) return x;
    return n;
}

int main() {
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long n;
        cin >> n;
        if (n < 2) cout << "none\n";
        else if (isPrime(n)) cout << "prime\n";
        else cout << "factor " << smallestFactor(n) << "\n";
    }
    return 0;
}
