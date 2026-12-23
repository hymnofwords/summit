// Brute force: try every way to line up the two words, recursively and without a table.
#include <bits/stdc++.h>
using namespace std;
string a, b;
int rec(size_t i, size_t j) {
    if (i == a.size()) return -2 * (int)(b.size() - j);
    if (j == b.size()) return -2 * (int)(a.size() - i);
    return max({rec(i + 1, j + 1) + (a[i] == b[j] ? 2 : -1), rec(i + 1, j) - 2, rec(i, j + 1) - 2});
}
int main() {
    cin >> a >> b;
    cout << rec(0, 0) << "\n";
}
