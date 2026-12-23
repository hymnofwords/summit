#include <iostream>
int main() {
    int n;
    long long s;
    std::cin >> n >> s;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long t = 0;
        for (int i = 0; i < n; ++i) t += (mask >> i & 1) ? -(i + 1) : i + 1;
        if (t == s) { std::cout << "YES\n"; return 0; }
    }
    std::cout << "NO\n";
}
