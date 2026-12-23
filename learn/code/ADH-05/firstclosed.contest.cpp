// The first closed door, contest version, with a pretend judge.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    int n, ans;
    string s;
    in >> n;
    ans = n + 1;
    for (int i = 1; i <= n && ans > n; ++i) {
        out << "? " << i << endl;
        in >> s;
        if (s == "closed") ans = i;
    }
    out << "! " << ans << endl;
}
// [endregion]

int main() {
    int n, p;
    cin >> n >> p;
    int reported = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') return {stoi(line.substr(2)) < p ? "open" : "closed"};
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    if (judge.starved || judge.lines > n + 1) return 1;
    cout << reported << "\n";
}
