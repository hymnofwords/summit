// Input: n m. Roll an m-sided die until the total reaches n or more. Output: expected number of rolls.
#include <bits/stdc++.h>
using namespace std;
// [region solve]
double expectedRolls(int n, int m) {
    vector<double> E(n + m + 1, 0.0);                  // E[s] = rolls still needed from total s; 0 once s >= n
    double window = 0;                                 // E[s+1] + ... + E[s+m]
    for (int s = n - 1; s >= 0; --s) {
        E[s] = 1 + window / m;                         // one roll, then continue from s + face
        window += E[s] - E[s + m];
    }
    return E[0];
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    printf("%.9f\n", expectedRolls(n, m));
}
