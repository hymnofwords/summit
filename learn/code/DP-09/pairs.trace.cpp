#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Array 1 2 1 1 2 1, two blocks: the order in which the middles are solved.\n\n| call: positions | allowed cuts | middle i | best cut | cost |\n|:---:|:---:|:---:|:---:|:---:|\n");
    vector<int> a = {1, 2, 1, 1, 2, 1};
    auto cost = [&](int l, int r) { int c = 0; for (int x = l; x < r; ++x) for (int y = x + 1; y < r; ++y) c += a[x] == a[y]; return c; };
    auto go = [&](auto&& self, int lo, int hi, int olo, int ohi) -> void {
        if (lo > hi) return;
        int mid = (lo + hi) / 2, best = INT_MAX, at = olo;
        for (int j = olo; j <= min(ohi, mid - 1); ++j) { int v = cost(0, j) + cost(j, mid); if (v < best) best = v, at = j; }
        printf("| %d to %d | %d to %d | %d | %d | %d |\n", lo, hi, olo, ohi, mid, at, best);
        self(self, lo, mid - 1, olo, at);
        self(self, mid + 1, hi, at, ohi);
    };
    go(go, 2, 6, 1, 5);
}
