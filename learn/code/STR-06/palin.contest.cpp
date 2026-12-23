#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
// [region snippet]
// shortest palindrome obtained by writing letters in front of s
string shortestPalindrome(const string& s) {
    string r(s.rbegin(), s.rend());
    string t = s + "#" + r;                    // longest prefix of s that equals a suffix of reversed s
    vector<int> pi(t.size(), 0);
    for (int i = 1; i < (int)t.size(); ++i) {
        int k = pi[i - 1];
        while (k && t[i] != t[k]) k = pi[k - 1];
        pi[i] = k + (t[i] == t[k]);
    }
    int keep = pi.back();                      // length of the longest palindromic prefix
    return r.substr(0, s.size() - keep) + s;
}
// [endregion]
int main() {
    string s;
    cin >> s;
    cout << shortestPalindrome(s) << "\n";
}
