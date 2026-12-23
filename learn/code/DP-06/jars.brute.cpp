#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> start(n);
    for (int& x : start) cin >> x;
    map<vector<int>, double> memo;
    function<double(vector<int>)> solve = [&](vector<int> s) {
        if (memo.count(s)) return memo[s];
        int full = 0;
        for (int x : s) full += x > 0;
        if (!full) return 0.0;
        double sum = n;                      // E = 1 + (empty/n) E + (1/n) * sum over nonempty
        for (int i = 0; i < n; ++i)
            if (s[i]) { vector<int> t = s; t[i]--; sum += solve(t); }
        return memo[s] = sum / full;
    };
    printf("%.9f\n", solve(start));
}
