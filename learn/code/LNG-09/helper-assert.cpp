#include <cassert>
#include <iostream>
#include <numeric>
using namespace std;

// [region tests]
bool isPrime(long long x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (long long d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

int digitSum(long long x) {
    unsigned long long m = x < 0 ? 0ULL - (unsigned long long)x : (unsigned long long)x;
    int s = 0;
    for (; m > 0; m /= 10) s += (int)(m % 10);
    return s;
}

long long myGcd(long long a, long long b) {
    unsigned long long ua = a < 0 ? 0ULL - (unsigned long long)a : (unsigned long long)a;
    unsigned long long ub = b < 0 ? 0ULL - (unsigned long long)b : (unsigned long long)b;
    while (ub != 0) {
        unsigned long long r = ua % ub;
        ua = ub;
        ub = r;
    }
    return (long long)ua;
}

int main() {
    assert(!isPrime(-5) && !isPrime(0) && !isPrime(1));
    assert(isPrime(2) && isPrime(3) && !isPrime(4));
    assert(!isPrime(9) && !isPrime(25) && isPrime(1000000007LL));
    assert(digitSum(0) == 0 && digitSum(-905) == 14);
    assert(myGcd(0, 0) == 0 && myGcd(0, 12) == 12 && myGcd(-18, 24) == 6);
    assert(myGcd(18, 30) == std::gcd(18, 30));
    cout << "All 6 helper checks passed.\n";
}
// [endregion]
