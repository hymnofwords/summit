// The light coin, contest version, with a pretend judge.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    int n, lo = 1, hi;
    string v;
    in >> n;
    hi = n;
    while (lo < hi) {
        int m = (hi - lo + 3) / 3;
        out << "? " << lo << " " << lo + m << " " << m << endl;
        in >> v;
        if (v == "<") hi = lo + m - 1;
        else if (v == ">") { lo += m; hi = lo + m - 1; }
        else lo += 2 * m;
    }
    out << "! " << lo << endl;
}
// [endregion]

int main() {
    int n, light;
    cin >> n >> light;
    int reported = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int a, b, m;
            sscanf(line.c_str() + 2, "%d %d %d", &a, &b, &m);
            long long left = 0, right = 0;
            for (int i = 0; i < m; ++i) {
                left += (a + i == light) ? 1 : 2;
                right += (b + i == light) ? 1 : 2;
            }
            return {left < right ? "<" : left > right ? ">" : "="};
        }
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int limit = 0;
    for (long long power = 1; power < n; power *= 3) ++limit;
    if (judge.starved || judge.lines > limit + 1) return 1;
    cout << reported << "\n";
}
