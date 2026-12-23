#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
// [region snippet]
// every period of s, smallest first: n minus each border length
vector<int> periods(const string& s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int k = pi[i - 1];
        while (k && s[i] != s[k]) k = pi[k - 1];
        pi[i] = k + (s[i] == s[k]);
    }
    vector<int> out;
    for (int b = pi[n - 1]; b > 0; b = pi[b - 1]) out.push_back(n - b);
    out.push_back(n);
    return out;
}
// [endregion]
int main() {
    string s;
    cin >> s;
    for (int p : periods(s)) cout << p << " ";
    cout << "\n";
}
