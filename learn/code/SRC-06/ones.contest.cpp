// Longest run after flips, contest version: a window that never shrinks.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;
    // [region snippet]
    // The window [l, r] only ever slides right or grows. When it holds too many zeros, move l one step
    // (the window keeps its length). Its final length is the answer: a longer window is never lost.
    int zeros = 0, l = 0;
    for (int r = 0; r < n; ++r) {
        zeros += s[r] == '0';
        if (zeros > k) zeros -= s[l++] == '0';
    }
    cout << n - l << "\n";
    // [endregion]
}
