#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    map<int, int> change;
    while (n--) { int a, b; cin >> a >> b; ++change[a]; --change[b]; }
    int now = 0, best = 0;
    for (auto [t, d] : change) best = max(best, now += d);
    cout << best << "\n";
}
