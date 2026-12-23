#include <bits/stdc++.h>
using namespace std;
// How often is the cheapest network unique when the costs are drawn from 1..K?
struct E { int a, b; long long w; };
int main() {
    mt19937_64 rng(20270404);
    printf("| largest cost K | graphs tried | share with a unique cheapest network | average raises needed to make it unique |\n|---:|---:|---:|---:|\n");
    for (long long K : {2LL, 5LL, 20LL, 1000LL, 1000000000LL}) {
        int trials = 2000, uniq = 0;
        long long raises = 0;
        for (int t = 0; t < trials; ++t) {
            int n = 60, m = 120;
            vector<E> e;
            for (int v = 2; v <= n; ++v) e.push_back({v, 1 + (int)(rng() % (v - 1)), 1 + (long long)(rng() % K)});
            while ((int)e.size() < m) e.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n), 1 + (long long)(rng() % K)});
            sort(e.begin(), e.end(), [](const E& x, const E& y) { return x.w < y.w; });
            vector<int> p(n + 1);
            iota(p.begin(), p.end(), 0);
            function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
            int extra = 0;
            for (size_t i = 0; i < e.size();) {
                size_t j = i;
                while (j < e.size() && e[j].w == e[i].w) ++j;
                int cand = 0, taken = 0;
                for (size_t k = i; k < j; ++k) cand += find(e[k].a) != find(e[k].b);
                for (size_t k = i; k < j; ++k) {
                    int a = find(e[k].a), b = find(e[k].b);
                    if (a != b) p[a] = b, ++taken;
                }
                extra += cand - taken;
                i = j;
            }
            uniq += extra == 0;
            raises += extra;
        }
        printf("| %lld | %d | %.1f%% | %.2f |\n", K, trials, 100.0 * uniq / trials, (double)raises / trials);
    }
}
