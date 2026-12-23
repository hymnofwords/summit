#include <bits/stdc++.h>
using namespace std;
// How much of the sorted edge list does Kruskal read before it has n - 1 picks?
// Random connected graphs: a random tree plus extra random edges, random costs.
struct E { int a, b; long long w; };
int main() {
    mt19937_64 rng(20270401);
    printf("| towns | roads | roads read before the tree is complete | share of the sorted list | roads picked |\n|---:|---:|---:|---:|---:|\n");
    for (int n : {1000, 10000, 100000})
        for (int factor : {2, 5, 20}) {
            int m = n * factor;
            vector<E> e;
            for (int v = 2; v <= n; ++v) e.push_back({v, 1 + (int)(rng() % (v - 1)), (long long)(rng() % 1000000000)});
            while ((int)e.size() < m) e.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n), (long long)(rng() % 1000000000)});
            sort(e.begin(), e.end(), [](const E& x, const E& y) { return x.w < y.w; });
            vector<int> p(n + 1);
            iota(p.begin(), p.end(), 0);
            function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
            int picked = 0;
            long long read = 0;
            for (const E& x : e) {
                ++read;
                int a = find(x.a), b = find(x.b);
                if (a != b) p[a] = b, ++picked;
                if (picked == n - 1) break;
            }
            printf("| %d | %d | %lld | %.1f%% | %d |\n", n, m, read, 100.0 * read / m, picked);
        }
}
