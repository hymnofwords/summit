#include <iostream>
using namespace std;

// Looks fine. For n near 2^31 the product x * x leaves the range of int.
bool isPrimeInt(int n) {
    if (n < 2) return false;
    for (int x = 2; x * x <= n; ++x)
        if (n % x == 0) return false;
    return true;
}

int main() {
    int n;
    cin >> n;
    cout << (isPrimeInt(n) ? "prime" : "not prime") << "\n";
    return 0;
}
