#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> name(n), out(n);
    vector<int> s(n), p(n);
    for (int i = 0; i < n; ++i) cin >> name[i] >> s[i] >> p[i];
    for (int i = 0; i < n; ++i) {          // a player's place = how many players beat them
        int place = 0;
        for (int j = 0; j < n; ++j) {
            bool beats = s[j] > s[i] || (s[j] == s[i] && p[j] < p[i]) || (s[j] == s[i] && p[j] == p[i] && name[j] < name[i]);
            place += beats;
        }
        out[place] = name[i];
    }
    for (auto& x : out) cout << x << "\n";
}
