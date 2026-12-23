#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<double> at(n, 0);                           // P(still below n with this total)
    at[0] = 1;
    double expected = 0;
    for (int t = 0; t < n; ++t) {                      // roll t+1 happens iff still below n after t rolls
        vector<double> next(n, 0);
        for (int s = 0; s < n; ++s) {
            expected += at[s];
            for (int f = 1; f <= m && s + f < n; ++f) next[s + f] += at[s] / m;
        }
        at = next;
    }
    printf("%.9f\n", expected);
}
