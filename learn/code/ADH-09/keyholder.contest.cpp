// The keyholder, contest version.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    int n, c = 1;
    string r;
    in >> n;
    auto knows = [&](int a, int b) { out << "? " << a << " " << b << endl; in >> r; return r == "yes"; };
    for (int i = 2; i <= n; ++i) if (knows(c, i)) c = i;
    for (int i = 1; i <= n && c > 0; ++i)
        if (i != c && (knows(c, i) || !knows(i, c))) c = -1;
    out << "! " << c << endl;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<string> knows(n);
    for (auto& row : knows) cin >> row;                      // hidden: knows[a][b] == '1' means a knows b
    int reported = -2, asked = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int a, b;
            sscanf(line.c_str() + 2, "%d %d", &a, &b);
            ++asked;
            if (a < 1 || a > n || b < 1 || b > n || a == b) return {"-1"};
            return {knows[a - 1][b - 1] == '1' ? "yes" : "no"};
        }
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    if (judge.starved || asked > 3 * (n - 1)) return 1;
    cout << reported << "\n";
}
