#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("2000 random queries on 2000 elements, the same queries for every block size.\n\n| block size | total pointer moves |\n|:---:|:---:|\n");
    mt19937 rng(7);
    vector<pair<int, int>> base(2000);
    for (auto& [l, r] : base) { l = rng() % 2000; r = rng() % 2000; if (l > r) swap(l, r); }
    for (int block : {1, 5, 15, 45, 135, 400, 2000}) {
        auto q = base;
        sort(q.begin(), q.end(), [&](auto x, auto y) { if (x.first / block != y.first / block) return x.first < y.first; return (x.first / block & 1) ? x.second > y.second : x.second < y.second; });
        long long total = 0; int L = 0, R = -1;
        for (auto [l, r] : q) { total += abs(L - l) + abs(R - r); L = l; R = r; }
        printf("| %d | %lld |\n", block, total);
    }
}
