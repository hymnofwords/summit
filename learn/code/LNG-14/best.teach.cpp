#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    pair<int, int> best{INT_MIN, 0};
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        best = max(best, {x, -i});
    }
    cout << best.first << " " << -best.second + 1 << "\n";
}
