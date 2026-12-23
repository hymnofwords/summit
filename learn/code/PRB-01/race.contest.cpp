#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    // [region snippet]
    vector<double> E(n + 1, 0);
    for (int s = n - 1; s >= 0; --s) {
        double sum = 0;
        for (int f = 1; f <= m && s + f < n; ++f) sum += E[s + f];
        E[s] = 1 + sum / m;
    }
    // [endregion]
    printf("%.9f\n", E[0]);
}
