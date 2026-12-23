// Example problem E1 of CMB-01.02 "The round dinner", teaching version.
// Input: t, then t lines "n m": n guests (3 <= n <= 20) at a round table; guests 1 and 2 must not sit
// next to each other. Seatings that differ by a rotation are the same. If m = 1, a seating and its
// mirror image are also the same. Print the number of different seatings.
#include <iostream>

// [region count]
long long factorial(int n) {          // n! for 0 <= n <= 20 (21! no longer fits in long long)
    long long f = 1;
    for (int i = 2; i <= n; i++) f *= i;
    return f;
}

long long roundDinner(int n, bool mirrorSame) {
    long long all = factorial(n - 1);            // round table: n! seatings, each rotation class has n of them
    long long together = 2 * factorial(n - 2);   // glue guests 1 and 2 into one block (2 inner orders), n - 1 units
    long long apart = all - together;            // complement
    if (mirrorSame) apart /= 2;                  // for n >= 3 a seating is never its own mirror image
    return apart;
}
// [endregion]

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        int n, m;
        std::cin >> n >> m;
        std::cout << roundDinner(n, m == 1) << '\n';
    }
    return 0;
}
