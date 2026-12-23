#include <bits/stdc++.h>
#include "graph.hpp"
using namespace std;
int main() {
    const vector<pair<int, int>> hidden = {{1, 2}, {2, 5}, {3, 6}, {5, 6}, {1, 6}};
    int asked = 0;
    cout << "| question | set | edges inside |\n|---|---|---|\n";
    EdgeFinder finder([&](const vector<int>& set) {
        long long count = 0;
        for (auto [a, b] : hidden)
            count += std::count(set.begin(), set.end(), a) && std::count(set.begin(), set.end(), b);
        string s;
        for (int v : set) s += (s.empty() ? "" : " ") + to_string(v);
        cout << "| " << ++asked << " | " << s << " | " << count << " |\n";
        return count;
    });
    finder.run(6);
    cout << "\nEdges found:";
    for (auto [a, b] : finder.edges) cout << " " << a << "-" << b;
    cout << ". Questions: " << asked << ", bound " << questionBound(6, 5) << ".\n\n";

    // Question counts on larger random graphs, against asking about every pair.
    cout << "| n | edges | questions | bound | pairs |\n|---|---|---|---|---|\n";
    mt19937 rng(13);
    for (auto [n, m] : vector<pair<int, int>>{{16, 8}, {64, 64}, {256, 256}, {256, 8000}}) {
        set<pair<int, int>> e;
        while (static_cast<int>(e.size()) < m) {
            const int a = 1 + rng() % n, b = 1 + rng() % n;
            if (a != b) e.insert(minmax(a, b));
        }
        long long q = 0;
        EdgeFinder f([&](const vector<int>& set) {
            vector<char> in(n + 1);
            for (int v : set) in[v] = 1;
            long long count = 0;
            ++q;
            for (auto [a, b] : e) count += in[a] && in[b];
            return count;
        });
        f.run(n);
        if (static_cast<int>(f.edges.size()) != m) return 1;
        cout << "| " << n << " | " << m << " | " << q << " | " << questionBound(n, m) << " | " << n * (n - 1) / 2 << " |\n";
    }
}
