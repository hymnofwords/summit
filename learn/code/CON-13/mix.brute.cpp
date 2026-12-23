#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    cin >> s;
    sort(s.begin(), s.end());
    do {
        bool ok = true;
        for (size_t i = 1; i < s.size(); ++i) ok &= s[i] != s[i - 1];
        if (ok) {
            cout << s << "\n";
            return 0;
        }
    } while (next_permutation(s.begin(), s.end()));
    cout << "-1\n";
}
