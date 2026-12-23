// Anagram windows, contest version: compare two letter-count arrays (26 comparisons per window).
#include <bits/stdc++.h>
using namespace std;

int main() {
    string t, p;
    cin >> t >> p;
    int n = t.size(), m = p.size(), count = 0;
    // [region snippet]
    array<int, 26> want{}, have{};               // letter counts of the pattern and of the current window
    for (char ch : p) ++want[ch - 'a'];
    for (int r = 0; r < n; ++r) {
        ++have[t[r] - 'a'];
        if (r >= m) --have[t[r - m] - 'a'];
        if (r >= m - 1 && have == want) ++count; // arrays compare element by element
    }
    // [endregion]
    cout << count << "\n";
}
