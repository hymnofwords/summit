// Brute force: plain minimax recursion without a table.
#include <bits/stdc++.h>
using namespace std;
string s;
int n, k;
bool win(int i) {
    for (int j = i + 1; j <= min(n - 1, i + k); ++j)
        if (s[j] == '.' && !win(j)) return true;
    return false;
}
int main() {
    cin >> n >> k >> s;
    int total = 0;
    for (int i = 0; i < n; ++i)
        if (s[i] == '.' && win(i)) ++total;
    cout << total << "\n";
}
