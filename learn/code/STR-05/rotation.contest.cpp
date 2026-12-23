#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// smallest start index of the lexicographically smallest rotation
int minimalRotation(const string& s) {
    int n = s.size(), i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n], b = s[(j + k) % n];
        if (a == b) {
            ++k;
            continue;
        }
        if (a > b) i += k + 1;                                   // none of i..i+k can be the answer
        else j += k + 1;
        if (i == j) ++j;
        k = 0;
    }
    return min(i, j);
}
// [endregion]
int main() {
    string s;
    cin >> s;
    cout << minimalRotation(s) << "\n";
}
