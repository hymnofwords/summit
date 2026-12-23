#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 2);
    const int n = 1 + rng() % (rng() % 5 == 0 ? 60 : 8), density = rng() % 4;
    vector<pair<int, int>> e;
    for (int a = 1; a <= n; ++a)
        for (int b = a + 1; b <= n; ++b)
            if (density == 3 || (density && rng() % (density == 1 ? 8 : 3) == 0)) e.push_back({a, b});
    printf("%d %zu\n", n, e.size());
    for (auto [a, b] : e) printf("%d %d\n", a, b);
}
