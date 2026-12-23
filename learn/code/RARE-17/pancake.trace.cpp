#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a{2, 1, 5, 4, 3};
    auto gaps = [&]() {
        int n = a.size(), c = 0;
        for (int i = 0; i < n; ++i) c += abs(a[i] - (i + 1 < n ? a[i + 1] : n + 1)) != 1;
        return c;
    };
    int limit = gaps();
    long long nodes = 0, cut = 0;
    function<bool(int, int)> dfs = [&](int g, int last) {
        ++nodes;
        if (g + gaps() > limit) { ++cut; return false; }
        if (is_sorted(a.begin(), a.end())) return true;
        for (int k = 2; k <= (int)a.size(); ++k) {
            if (k == last) continue;
            reverse(a.begin(), a.begin() + k);
            bool found = dfs(g + 1, k);
            reverse(a.begin(), a.begin() + k);
            if (found) return true;
        }
        return false;
    };
    cout << "Stack 2 1 5 4 3, top first. It has " << limit << " gaps at the start.\n\n| bound | positions visited | positions cut | solved |\n|:---:|:---:|:---:|:---:|\n";
    for (;; ++limit) {
        nodes = cut = 0;
        bool ok = dfs(0, 0);
        cout << "| " << limit << " | " << nodes << " | " << cut << " | " << (ok ? "yes" : "no") << " |\n";
        if (ok) break;
    }
}
