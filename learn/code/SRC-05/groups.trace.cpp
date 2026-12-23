#include <bits/stdc++.h>
using namespace std;
// Heights 4 9 5 12 11 3 8, at most three groups: the smallest largest spread.
int main() {
    vector<int> h = {4, 9, 5, 12, 11, 3, 8};
    int k = 3, lo = -1, hi = 12 - 3;
    cout << "| step | lo | hi | mid = spread limit | groups the greedy walk forms | count | at most 3? | what changes |\n|---:|---:|---:|---:|---|---:|:---:|---|\n";
    for (int step = 1; hi - lo > 1; ++step) {
        int mid = lo + (hi - lo) / 2;
        vector<vector<int>> groups(1, vector<int>{h[0]});
        int low = h[0], high = h[0];
        for (size_t i = 1; i < h.size(); ++i) {
            int x = h[i];
            if (max(high, x) - min(low, x) > mid) { groups.push_back({x}); low = high = x; }
            else { groups.back().push_back(x); low = min(low, x); high = max(high, x); }
        }
        string text;
        for (auto& g : groups) { text += "["; for (size_t i = 0; i < g.size(); ++i) text += (i ? " " : "") + to_string(g[i]); text += "] "; }
        bool ok = (int)groups.size() <= k;
        cout << "| " << step << " | " << lo << " | " << hi << " | " << mid << " | " << text << "| " << groups.size() << " | " << (ok ? "yes" : "no") << " | " << (ok ? "hi = " : "lo = ") << mid << " |\n";
        (ok ? hi : lo) = mid;
    }
    cout << "\nThe markers are neighbours (lo = " << lo << ", hi = " << hi << "): the answer is " << hi << ".\n";
}
