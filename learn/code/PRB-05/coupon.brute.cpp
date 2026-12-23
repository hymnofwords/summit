#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> w(n);
    for (int& x : w) cin >> x;
    double total = accumulate(w.begin(), w.end(), 0), answer = 0;
    for (int s = 1; s < (1 << n); ++s) {          // maximum-minimum identity
        double p = 0;
        for (int i = 0; i < n; ++i)
            if (s >> i & 1) p += w[i];
        answer += (__builtin_popcount(s) % 2 ? 1 : -1) * total / p;
    }
    cout << fixed << setprecision(9) << answer << "\n";
}
