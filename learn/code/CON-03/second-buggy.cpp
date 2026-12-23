// The "duplicates" bug from the edge-case table, as a complete program.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int best = INT_MIN, second = INT_MIN;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if (x > best) { second = best; best = x; }
        else if (x > second) second = x;
    }
    if (second == INT_MIN) cout << "none\n";
    else cout << second << "\n";
}
