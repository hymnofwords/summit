// CON-01.02 "Library returns".
// Each late day costs 3 coins, but one book never costs more than 40 coins.
// A book returned on or before its due day costs nothing.
// Input: n, then n lines "due returned". Output: the total fee.
// Limits: 1 <= n <= 200000, 1 <= due, returned <= 1000000000.
// [region returns]
#include <iostream>

int main() {
    int n;
    std::cin >> n;
    long long total = 0;                      // at most 200000 * 40 = 8000000, but see below
    for (int i = 0; i < n; i++) {
        long long due, returned;              // long long: 3 * (10^9 - 1) does not fit in int
        std::cin >> due >> returned;
        if (returned > due) {                 // late: on time costs nothing
            long long fee = 3 * (returned - due);
            if (fee > 40) fee = 40;           // the cap for one book
            total += fee;
        }
    }
    std::cout << total << "\n";
    return 0;
}
// [endregion]
