// Find every broken lamp. One question per split: the right half is what the left half does not explain.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    auto count = [&](int l, int r) {
        out << "? " << l << " " << r << endl;
        int c;
        in >> c;
        return c;
    };
    vector<int> found;
    function<void(int, int, int)> search = [&](int l, int r, int broken) {
        if (broken == 0) return;                             // nothing here: stop
        if (broken == r - l + 1) {                           // all of them: stop, no more questions needed
            for (int i = l; i <= r; ++i) found.push_back(i);
            return;
        }
        int mid = (l + r) / 2;
        int left = count(l, mid);
        search(l, mid, left);
        search(mid + 1, r, broken - left);                   // free: never ask about the right half
    };
    search(1, n, count(1, n));
    out << "! " << found.size();
    for (int i : found) out << " " << i;
    out << endl;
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
