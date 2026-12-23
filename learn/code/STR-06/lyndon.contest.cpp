#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
// [region snippet]
// Duval: cut s into non-increasing Lyndon words; the same scan finds the smallest rotation
vector<string> duval(const string& s) {
    vector<string> out;
    int n = s.size(), i = 0;
    while (i < n) {
        int j = i + 1, k = i;                    // s[i..j) is a prefix of a repeated Lyndon word
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;              // the whole prefix becomes one longer Lyndon word
            else ++k;                            // still repeating with period j - k
            ++j;
        }
        while (i <= k) out.push_back(s.substr(i, j - k)), i += j - k;
    }
    return out;
}
string smallestRotation(const string& s) {
    string t = s + s;
    int start = 0, pos = 0;
    for (const string& w : duval(t)) {
        if (pos < (int)s.size()) start = pos;    // last factor that starts in the first copy
        pos += w.size();
    }
    return t.substr(start, s.size());
}
// [endregion]
int main() {
    string s;
    cin >> s;
    for (const string& w : duval(s)) cout << w << " ";
    cout << "\n" << smallestRotation(s) << "\n";
}
