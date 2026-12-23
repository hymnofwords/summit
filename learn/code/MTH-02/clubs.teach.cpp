#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> m(n);
    for (auto& row : m) cin >> row;
    // Smallest triple i < j < k (in dictionary order) whose three pairs are all '1' or all '0'.
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k = j + 1; k < n; ++k) {
                char x = m[i][j], y = m[j][k], z = m[i][k];
                if (x == y && y == z) {
                    cout << i + 1 << " " << j + 1 << " " << k + 1 << " " << (x == '1' ? "CLUB" : "STRANGERS") << "\n";
                    return 0;
                }
            }
    cout << "NONE\n";
}
