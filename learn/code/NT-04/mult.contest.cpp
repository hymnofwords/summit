#include <iostream>
#include <vector>
using namespace std;
int main() {
    int n;
    cin >> n;
    // [region snippet]
    // Linear sieve for a multiplicative f: keep low[v] = the full power of the smallest prime inside v.
    vector<int> pr, low(n + 1), ex(n + 1);
    vector<long long> S(n + 1), C(n + 1);
    S[1] = C[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!low[i]) pr.push_back(i), low[i] = i, ex[i] = 1;
        if (low[i] == i) {                                    // i = p^k
            int k = ex[i], p = i; for (int q : pr) if (i % q == 0) { p = q; break; }
            S[i] = (long long)(k + 1) * i - (long long)k * (i / p);
            C[i] = 2 * k + 1;
        } else {                                              // two coprime parts
            S[i] = S[low[i]] * S[i / low[i]];
            C[i] = C[low[i]] * C[i / low[i]];
        }
        for (int p : pr) {
            if ((long long)p * i > n) break;
            if (i % p == 0) { low[p * i] = low[i] * p; ex[p * i] = ex[i] + 1; break; }
            low[p * i] = p; ex[p * i] = 1;
        }
    }
    // [endregion]
    cout << S[n] << ' ' << C[n] << "\n";
}
