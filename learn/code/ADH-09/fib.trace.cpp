#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> h{4, 9, 15, 22, 30, 41, 39, 33, 26, 18, 11, 6};  // 12 places, peak at place 6
    int n = h.size(), asked = 0;
    printf("Twelve places with hidden heights 4 9 15 22 30 41 39 33 26 18 11 6.\n\n");
    printf("| round | interval (a, a+L) | probes x, y | heights | keep | questions so far |\n|---:|---|---|---|---|---:|\n");
    vector<long long> f{1, 2};
    while (f.back() < n + 1) f.push_back(f.end()[-1] + f.end()[-2]);
    map<long long, long long> known;
    auto height = [&](long long i) -> long long {
        if (i > n) return -i;
        if (!known.count(i)) { ++asked; known[i] = h[i - 1]; }
        return known[i];
    };
    long long a = 0;
    int round = 0;
    for (int k = static_cast<int>(f.size()) - 1; k > 1; --k) {
        long long x = a + f[k] - f[k - 1], y = a + f[k - 1];
        long long hx = height(x), hy = height(y);
        bool up = hx < hy;
        auto show = [&](long long i, long long v) { return i > n ? string("imaginary") : to_string(v); };
        printf("| %d | (%lld, %lld) | %lld, %lld | %s, %s | %s | %d |\n", ++round, a, a + f[k], x, y,
               show(x, hx).c_str(), show(y, hy).c_str(), up ? "right of x" : "left of y", asked);
        if (up) a = x;
    }
    printf("\nOne place is left: %lld. It cost %d questions.\n", a + 1, asked);
}
