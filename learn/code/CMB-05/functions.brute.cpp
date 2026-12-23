#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> allowed(n + 1, 0), f(n, 0);
    for (int len = 1; len <= n; ++len) std::cin >> allowed[len];
    long long good = 0;
    while (true) {
        bool ok = true;
        for (int v = 0; v < n; ++v) {
            int x = v;
            for (int i = 0; i < n; ++i) x = f[x];      // now on a cycle
            int len = 1;
            for (int y = f[x]; y != x; y = f[y]) ++len;
            ok = ok && allowed[len];
        }
        good += ok;
        int i = 0;
        while (i < n && f[i] == n - 1) f[i++] = 0;
        if (i == n) break;
        ++f[i];
    }
    std::cout << good % 1000000007 << '\n';
}
