#include <bits/stdc++.h>
using namespace std;
// Earliest-end-first on eight events. An event may start exactly when the last chosen one ends.
int main() {
    vector<pair<int, int>> ev = {{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9}, {6, 10}, {8, 11}};
    sort(ev.begin(), ev.end(), [](const auto& a, const auto& b) { return a.second != b.second ? a.second < b.second : a.first < b.first; });
    cout << "| event (start, end) | last chosen end before | starts at or after it? | decision |\n|---|---:|---|---|\n";
    int last = INT_MIN, count = 0;
    for (auto [s, e] : ev) {
        bool ok = s >= last;
        cout << "| (" << s << ", " << e << ") | " << (last == INT_MIN ? string("none") : to_string(last)) << " | " << (ok ? "yes" : "no") << " | " << (ok ? "take" : "skip") << " |\n";
        if (ok) { ++count; last = e; }
    }
    cout << "\nChosen: " << count << " events.\n";
}
