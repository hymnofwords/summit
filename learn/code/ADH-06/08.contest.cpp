#include <bits/stdc++.h>
using namespace std;

// [region solve]
// O(n log n). Ghosts give the time; the fixed order gives the name.
int main() {
    long long len;
    int n, k = 0;
    cin >> len >> n;
    vector<pair<long long, int>> order(n);
    long long left = -1, right = -1;
    for (int i = 0; i < n; ++i) {
        long long x;
        char d;
        cin >> x >> d;
        order[i] = {x, i + 1};
        if (d == 'L') ++k, left = max(left, x);
        else right = max(right, len - x);
    }
    ranges::sort(order);
    long long t = max(left, right);
    set<int> who;
    if (left == t) who.insert(order[k - 1].second);
    if (right == t) who.insert(order[k].second);
    cout << t;
    for (int w : who) cout << ' ' << w;
    cout << '\n';
}
// [endregion]
