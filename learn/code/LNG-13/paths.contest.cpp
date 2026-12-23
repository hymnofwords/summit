#include <bits/stdc++.h>
using namespace std;

int cur[1005], prv[1005];

int main() {
    const int MOD = 1'000'000'007;
    int rows, cols;
    cin >> rows >> cols;
    prv[1] = 1;
    for (int r = 0; r < rows; ++r) {
        string s;
        cin >> s;
        for (int c = 1; c <= cols; ++c) cur[c] = s[c - 1] == '#' ? 0 : (cur[c - 1] + prv[c]) % MOD;
        swap(cur, prv);
        cur[0] = 0;
    }
    cout << prv[cols] << "\n";
}
