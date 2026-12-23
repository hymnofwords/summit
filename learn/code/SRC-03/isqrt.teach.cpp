// Integer square root: for each N (0 <= N <= 10^18) print the largest x with x * x <= N.
#include <iostream>

// [region isqrt]
// "Is x too big?" is no, no, ..., no, yes, yes, ... as x grows: one boundary.
bool tooBig(long long x, long long N) {
    return x * x > N;                  // x <= 10^9 + 1, so x * x < 1.1 * 10^18: no overflow
}

long long integerSqrt(long long N) {
    long long lo = 0;                  // 0 * 0 = 0 <= N: a sure "no"
    long long hi = 1000000001;         // hi * hi > 10^18 >= N: a sure "yes"
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (tooBig(mid, N)) hi = mid; else lo = mid;
    }
    return lo;                         // the last "no": the largest x with x * x <= N
}
// [endregion]

int main() {
    int t;
    std::cin >> t;
    for (int i = 0; i < t; i++) {
        long long N;
        std::cin >> N;
        std::cout << integerSqrt(N) << '\n';
    }
    return 0;
}
