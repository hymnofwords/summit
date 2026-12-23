#include <bits/stdc++.h>
using namespace std;
// Positions 1 2 4 8 9 12, three tents: largest smallest gap.
int main() {
    vector<int> pos = {1, 2, 4, 8, 9, 12};
    int k = 3, lo = 0, hi = (pos.back() - pos.front()) / (k - 1) + 1;
    cout << "| step | lo (works) | hi (fails) | mid = gap tried | tents the greedy walk places | enough (3)? | what changes |\n|---:|---:|---:|---:|---|:---:|---|\n";
    for (int step = 1; hi - lo > 1; ++step) {
        int mid = lo + (hi - lo) / 2, last = pos[0], cnt = 1;
        string at = to_string(pos[0]);
        for (int x : pos) if (x - last >= mid) { ++cnt; last = x; at += ", " + to_string(x); }
        bool ok = cnt >= k;
        cout << "| " << step << " | " << lo << " | " << hi << " | " << mid << " | " << at << " (" << cnt << ") | " << (ok ? "yes" : "no") << " | " << (ok ? "lo = " : "hi = ") << mid << " |\n";
        (ok ? lo : hi) = mid;
    }
    cout << "\nThe markers are neighbours (lo = " << lo << ", hi = " << hi << "): the largest gap that works is " << lo << ".\n";
}
