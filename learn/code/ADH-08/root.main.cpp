#include <algorithm>
#include <iostream>
#include "root.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<int> p(n), q;
    for (int& x : p) { std::cin >> x; --x; }
    if (!square_root(p, q)) { std::cout << "NO\n"; return 0; }
    std::vector<int> s = q;
    std::sort(s.begin(), s.end());
    bool good = true;
    for (int i = 0; i < n; ++i) good &= s[i] == i;
    for (int i = 0; good && i < n; ++i) good = q[q[i]] == p[i];
    std::cout << (good ? "YES" : "BROKEN") << '\n';
}
