#include <bits/stdc++.h>
using namespace std;
// Minimum pins for closed intervals: sort by right end, pin at the right end of the first interval not yet stabbed.
int main() {
    vector<pair<int, int>> iv = {{1, 4}, {2, 3}, {3, 8}, {6, 9}, {7, 12}, {10, 11}};
    sort(iv.begin(), iv.end(), [](const auto& a, const auto& b) { return a.second != b.second ? a.second < b.second : a.first < b.first; });
    cout << "| interval | latest pin so far | stabbed by it? | action |\n|---|---:|---|---|\n";
    int pin = INT_MIN, count = 0;
    for (auto [l, r] : iv) {
        bool hit = l <= pin;
        cout << "| [" << l << ", " << r << "] | " << (pin == INT_MIN ? string("none") : to_string(pin)) << " | " << (hit ? "yes" : "no") << " | " << (hit ? "nothing" : "pin at " + to_string(r)) << " |\n";
        if (!hit) { pin = r; ++count; }
    }
    cout << "\nPins used: " << count << ".\n";
}
