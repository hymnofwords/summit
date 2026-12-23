#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// cut s into non-increasing Lyndon words (each strictly smaller than all of its rotations)
vector<string> lyndon(const string& s) {
    int n = s.size(), i = 0;
    vector<string> factors;
    while (i < n) {
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {                          // s[i..j) is a power of a Lyndon word, plus a prefix
            if (s[k] < s[j]) k = i;                              // everything read so far is one longer word
            else ++k;                                            // still repeating with period j - k
            ++j;
        }
        while (i <= k) {                                         // emit the complete repetitions
            factors.push_back(s.substr(i, j - k));
            i += j - k;
        }
    }
    return factors;
}
// [endregion]
int main() {
    string s;
    cin >> s;
    for (auto& w : lyndon(s)) cout << w << " ";
    cout << "\n";
}
