#include <bits/stdc++.h>
using namespace std;
// Three ways to run a Dijkstra-style search when some road costs are negative (and there is no negative cycle).
//  A: the usual Dijkstra: a town is final the first time it comes out of the heap.
//  B: add the most negative cost to every road so that all costs are >= 0, then run A on the shifted costs
//     and report the real cost of the route it found.
//  C: the lazy version with no "final" flag: only skip heap entries that are worse than the current distance.
// Reference answers come from Bellman-Ford.
struct R { int a, b, c; };
const long long INF = LLONG_MAX / 4;

// One search. shift is added to every cost. useFinal: freeze a town when it first comes out. Returns real route costs.
vector<long long> search(int n, const vector<R>& rs, int shift, bool useFinal, long long& pops) {
    vector<vector<array<int, 2>>> adj(n + 1);
    for (auto& r : rs) adj[r.a].push_back({r.b, r.c});
    vector<long long> key(n + 1, INF), real(n + 1, INF);
    vector<char> final_(n + 1, 0);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    key[1] = 0; real[1] = 0; pq.push({0, 1});
    while (!pq.empty()) {
        auto [x, v] = pq.top(); pq.pop();
        if (x > key[v]) continue;
        if (useFinal) { if (final_[v]) continue; final_[v] = 1; }
        ++pops;
        for (auto [u, c] : adj[v]) {
            if (useFinal && final_[u]) continue;
            if (x + c + shift < key[u]) { key[u] = x + c + shift; real[u] = real[v] + c; pq.push({key[u], u}); }
        }
    }
    return real;
}

int main() {
    mt19937_64 rng(5);
    printf("| share of roads with a negative cost | graphs tried | A: wrong answers | B: wrong answers | C: wrong answers | C: pops compared with A |\n|---:|---:|---:|---:|---:|---:|\n");
    for (int negPct : {0, 10, 30, 50}) {
        int tried = 4000, wrongA = 0, wrongB = 0, wrongC = 0;
        long long popsA = 0, popsC = 0;
        for (int t = 0; t < tried; ++t) {
            int n = 3 + rng() % 6, m = 2 + rng() % 14;
            vector<R> rs;
            for (int i = 0; i < m; ++i) {
                int a = 1 + rng() % n, b = 1 + rng() % n;
                int c = (int)(rng() % 100) < negPct ? -(int)(rng() % 5) - 1 : (int)(rng() % 10);
                rs.push_back({a, b, c});
            }
            // raise negative roads one unit at a time until Bellman-Ford finds no negative cycle
            for (;;) {
                vector<long long> bf(n + 1, 0);
                bool cycle = false;
                for (int round = 0; round <= n; ++round) {
                    bool ch = false;
                    for (auto& r : rs) if (bf[r.a] + r.c < bf[r.b]) { bf[r.b] = bf[r.a] + r.c; ch = true; }
                    if (!ch) break;
                    if (round == n) cycle = true;
                }
                if (!cycle) break;
                for (auto& r : rs) if (r.c < 0) { ++r.c; break; }
            }
            vector<long long> ref(n + 1, INF); ref[1] = 0;
            for (int round = 0; round < n; ++round) for (auto& r : rs) if (ref[r.a] < INF && ref[r.a] + r.c < ref[r.b]) ref[r.b] = ref[r.a] + r.c;
            int low = 0; for (auto& r : rs) low = min(low, r.c);
            long long pa = 0, pb = 0, pc = 0;
            wrongA += search(n, rs, 0, true, pa) != ref;
            wrongB += search(n, rs, -low, true, pb) != ref;
            wrongC += search(n, rs, 0, false, pc) != ref;
            popsA += pa; popsC += pc;
        }
        printf("| %d%% | %d | %d | %d | %d | %.2f times |\n", negPct, tried, wrongA, wrongB, wrongC, (double)popsC / popsA);
    }
}
