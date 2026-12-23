#include <iostream>
using namespace std;

int main() {
    long long n = 36;
    cout << "| i | i * i | n % i | divisors found |\n|---:|---:|---:|---|\n";
    for (long long i = 1; i * i <= n; ++i) {
        cout << "| " << i << " | " << i * i << " | " << n % i << " | ";
        if (n % i != 0) cout << "none |\n";
        else if (i != n / i) cout << i << " and " << n / i << " |\n";
        else cout << i << " (once, a square root) |\n";
    }
    return 0;
}
