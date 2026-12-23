// nobump: permutations of 1..n in which no two neighbours differ by exactly 1.
// Print how many there are, and the k-th of them in lexicographic order (or "none" if k is too large).
#include <bits/stdc++.h>
using namespace std;

// [region solve]
struct Answer {
    long long count = 0;
    vector<int> kth;                                   // empty when there are fewer than k
};

Answer solve(int n, long long k) {
    Answer ans;
    vector<int> cur;
    vector<bool> used(n + 1, false);
    // A lambda cannot name itself, so it receives itself as the first parameter.
    auto dfs = [&](auto&& self) -> void {
        if ((int)cur.size() == n) {
            if (++ans.count == k) ans.kth = cur;
            return;
        }
        for (int v = 1; v <= n; ++v) {                 // increasing v: permutations arrive in lexicographic order
            if (used[v]) continue;
            if (!cur.empty() && abs(cur.back() - v) == 1) continue;
            used[v] = true;
            cur.push_back(v);
            self(self);
            cur.pop_back();
            used[v] = false;
        }
    };
    dfs(dfs);
    return ans;
}
// [endregion]

int main() {
    int n;
    long long k;
    scanf("%d %lld", &n, &k);
    Answer a = solve(n, k);
    printf("%lld\n", a.count);
    if (a.kth.empty()) puts("none");
    else for (size_t i = 0; i < a.kth.size(); ++i) printf("%d%c", a.kth[i], i + 1 == a.kth.size() ? '\n' : ' ');
}
