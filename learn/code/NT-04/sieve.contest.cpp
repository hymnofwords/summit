#include <iostream>
#include <vector>
using namespace std;
int main() {
    int n;
    cin >> n;
    // [region snippet]
    vector<int> spf(n + 1), pr;
    for (int i = 2; i <= n; ++i) {
        if (!spf[i]) spf[i] = i, pr.push_back(i);
        for (size_t k = 0; k < pr.size() && pr[k] <= spf[i] && i <= n / pr[k]; ++k) spf[i * pr[k]] = pr[k];
    }
    // [endregion]
    long long sum = 0;
    for (int v = 2; v <= n; ++v) sum += spf[v];
    cout << pr.size() << ' ' << sum << "\n";
}
