#include <bits/stdc++.h>
using namespace std;
int k, m;
vector<long long> c;
void roll(int d, int best) {
    if (d == k) { ++c[best]; return; }
    for (int f = 1; f <= m; ++f) roll(d + 1, max(best, f));
}
int main() {
    cin >> k >> m;
    c.assign(m + 1, 0);
    roll(0, 0);
    for (int v = 1; v <= m; ++v) cout << c[v] << " ";
    cout << "\n";
}
