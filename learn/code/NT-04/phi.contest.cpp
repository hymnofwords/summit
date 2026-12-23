#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
int main() {
    int n;
    cin >> n;
    // [region snippet]
    vector<int> phi(n + 1);
    iota(phi.begin(), phi.end(), 0);
    for (int p = 2; p <= n; ++p)
        if (phi[p] == p)                                   // untouched, so p is prime
            for (int v = p; v <= n; v += p) phi[v] -= phi[v] / p;
    // [endregion]
    long long sum = 0;
    for (int v = 1; v <= n; ++v) sum += phi[v];
    cout << phi[n] << ' ' << sum << "\n";
}
