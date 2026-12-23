#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    cin >> n >> k;
    long long total = 1;
    for (int i = 0; i < n; ++i) total *= k;
    vector<string> necks, lyndon;
    for (int len = 1; len <= n; ++len) {
        long long t = 1;
        for (int i = 0; i < len; ++i) t *= k;
        for (long long c = 0; c < t; ++c) {
            string s(len, '0');
            long long x = c;
            for (int i = len - 1; i >= 0; --i) s[i] = char('0' + x % k), x /= k;
            bool least = true, strict = true;
            for (int r = 1; r < len; ++r) {
                string u = s.substr(r) + s.substr(0, r);
                if (u < s) least = false;
                if (u <= s) strict = false;
            }
            if (len == n && least) necks.push_back(s);
            if (strict && n % len == 0) lyndon.push_back(s);
        }
    }
    sort(lyndon.begin(), lyndon.end());
    cout << necks.size() << "\n";
    for (auto& s : necks) cout << s << "\n";
    for (auto& s : lyndon) cout << s;
    cout << "\n";
}
