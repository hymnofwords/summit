#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// expected number of draws until every one of n types has appeared; type i has probability w[i] / total
double expectedDraws(const vector<int>& w) {
    int n = w.size(), total = accumulate(w.begin(), w.end(), 0);
    vector<double> e(1 << n, 0.0);                    // e[have] = expected draws still needed
    for (int have = (1 << n) - 2; have >= 0; --have) {
        double sum = total, fresh = 0;
        for (int i = 0; i < n; ++i)
            if (!(have >> i & 1)) sum += w[i] * e[have | 1 << i], fresh += w[i];
        e[have] = sum / fresh;                        // the self-loop has been solved for
    }
    return e[0];
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> w(n);
    for (int& x : w) cin >> x;
    cout << fixed << setprecision(9) << expectedDraws(w) << "\n";
}
