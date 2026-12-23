// The same order comes from sorting 0..n-1 by their bits read from the lowest.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> v(n);
    for (int i = 0; i < n; ++i) v[i] = i;
    std::sort(v.begin(), v.end(), [](int x, int y) {
        int diff = x ^ y;
        return diff != 0 && !(x & (diff & -diff));
    });
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k = j + 1; k < n; ++k) assert(v[i] + v[k] != 2 * v[j]);
    while (q--) {
        int k;
        std::cin >> k;
        std::cout << v[k - 1] + 1 << '\n';
    }
}
