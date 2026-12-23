// "Triangle of cans": row k of a display holds k cans, so k full rows hold k(k+1)/2 cans.
// For each N (1 <= N <= 10^18), print the smallest number of rows whose full triangle holds at least N cans.
#include <iostream>

// [region enough]
// "Do k full rows hold at least N cans?" is no, ..., no, yes, yes, ... as k grows.
bool enough(long long k, long long N) {
    return k * (k + 1) / 2 >= N;       // k <= 2 * 10^9, so k * (k + 1) <= 4 * 10^18 + 2 * 10^9: fits in long long
}
// [endregion]

// [region rows]
long long rowsNeeded(long long N) {
    long long lo = 0;                  // 0 rows hold 0 cans < N (N >= 1): a sure "no"
    long long hi = 2000000000;         // 2 * 10^9 rows hold about 2 * 10^18 cans >= N: a sure "yes"
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (enough(mid, N)) hi = mid; else lo = mid;
    }
    return hi;                         // the first "yes"
}
// [endregion]

int main() {
    int t;
    std::cin >> t;
    for (int i = 0; i < t; i++) {
        long long N;
        std::cin >> N;
        std::cout << rowsNeeded(N) << '\n';
    }
    return 0;
}
