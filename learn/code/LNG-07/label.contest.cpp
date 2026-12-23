#include <iostream>
using namespace std;

// Print length and the extra amount needed to reach a multiple of ten.
void label(long long x) {
    int n = 0, sum = 0;
    do {
        sum += (n % 2 == 0 ? 1 : 3) * (x % 10);
        x /= 10;
        ++n;
    } while (x);
    cout << n << ' ' << (10 - sum % 10) % 10 << '\n';
}

int main() {
    long long x;
    cin >> x;
    label(x);
}
