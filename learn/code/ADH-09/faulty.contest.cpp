// Every broken lamp, contest version with an explicit stack.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    int n, total;
    in >> n;
    auto ask = [&](int l, int r) { int c; out << "? " << l << " " << r << endl; in >> c; return c; };
    total = ask(1, n);
    vector<array<int, 3>> st{{1, n, total}};
    string ans = "! " + to_string(total);
    while (!st.empty()) {
        auto [l, r, c] = st.back();
        st.pop_back();
        if (!c) continue;
        if (c == r - l + 1) { for (int i = l; i <= r; ++i) ans += " " + to_string(i); continue; }
        int m = (l + r) / 2, a = ask(l, m);
        st.push_back({m + 1, r, c - a});                     // pushed first, so handled after the left half
        st.push_back({l, m, a});
    }
    out << ans << endl;
}
// [endregion]

int main() {
    int n;
    string s;
    cin >> n >> s;                                           // hidden: '1' marks a broken lamp
    vector<int> prefix(n + 1, 0);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + (s[i] == '1');
    string reported;
    int asked = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int l, r;
            sscanf(line.c_str() + 2, "%d %d", &l, &r);
            ++asked;
            if (l < 1 || r > n || l > r) return {"-1"};
            return {to_string(prefix[r] - prefix[l - 1])};
        }
        reported = line.substr(2);
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int levels = 0;
    while ((1 << levels) < n) ++levels;
    if (judge.starved || asked > 1 + prefix[n] * levels) return 1;
    cout << reported << "\n";
}
