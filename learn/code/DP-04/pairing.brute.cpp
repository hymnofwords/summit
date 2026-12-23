#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto& row : c) for (auto& x : row) cin >> x;
    vector<int> used(n);
    function<long long()> go = [&]() -> long long {
        int i = 0;
        while (i < n && used[i]) ++i;
        if (i == n) return 0;
        long long best = LLONG_MIN;
        used[i] = 1;
        for (int j = 0; j < n; ++j)
            if (!used[j]) used[j] = 1, best = max(best, c[i][j] + go()), used[j] = 0;
        used[i] = 0;
        return best;
    };
    cout << go() << "\n";
}
