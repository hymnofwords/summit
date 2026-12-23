#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> p(n), q(n);
    for (int& x : p) { std::cin >> x; --x; }
    std::iota(q.begin(), q.end(), 0);
    do {
        bool good = true;
        for (int i = 0; i < n; ++i) good &= q[q[i]] == p[i];
        if (good) { std::cout << "YES\n"; return 0; }
    } while (std::next_permutation(q.begin(), q.end()));
    std::cout << "NO\n";
}
