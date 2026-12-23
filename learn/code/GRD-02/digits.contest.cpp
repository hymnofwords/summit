#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    int k;
    cin >> s >> k;
    // [region snippet]
    // Slower but short: k times, delete the first character that is larger than its right neighbour (or the last one).
    while (k--) {
        size_t i = 0;
        while (i + 1 < s.size() && s[i] <= s[i + 1]) ++i;
        s.erase(i, 1);
    }
    cout << s << "\n";
    // [endregion]
}
