#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;
    int best = 0;
    for (int l = 0; l < n; ++l)
        for (int r = l; r < n; ++r) {
            int zeros = 0;
            for (int i = l; i <= r; ++i) zeros += s[i] == '0';
            if (zeros <= k) best = max(best, r - l + 1);
        }
    cout << best << "\n";
}
