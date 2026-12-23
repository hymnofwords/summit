// Brute force for "Teams with a captain": every team as a bitmask, then every captain (and vice-captain). n <= 16.
#include <iostream>

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        long long n;
        int c;
        std::cin >> n >> c;
        long long count = 0;
        for (long long mask = 1; mask < (1LL << n); mask++)
            for (int cap = 0; cap < n; cap++) {
                if (!(mask >> cap & 1)) continue;
                if (c == 1) { count++; continue; }
                for (int vice = 0; vice < n; vice++)
                    if (vice != cap && (mask >> vice & 1)) count++;
            }
        std::cout << count % 1000000007 << '\n';
    }
    return 0;
}
