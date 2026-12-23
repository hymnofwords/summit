// Brute force for "Playlist shuffles": tries every order with next_permutation (n <= 8).
// Songs 0 .. k-1 are slow.
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        int n, k;
        std::cin >> n >> k;
        std::vector<int> order(n);
        for (int i = 0; i < n; i++) order[i] = i;
        long long found = 0;
        do {
            bool ok = true;
            for (int i = 0; i + 1 < n; i++)
                if (order[i] < k && order[i + 1] < k) ok = false;
            if (ok) found++;
        } while (std::next_permutation(order.begin(), order.end()));
        std::cout << found % 1000000007 << '\n';
    }
    return 0;
}
