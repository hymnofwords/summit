// Largest number in a hidden row, contest version, with a pretend judge.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    long long best = LLONG_MIN, v;
    for (int i = 1; i <= n; ++i) {
        out << "? " << i << endl;
        in >> v;
        best = max(best, v);
    }
    out << "! " << best << endl;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> row(n);
    for (auto& x : row) cin >> x;
    long long reported = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') return {to_string(row[stoi(line.substr(2)) - 1])};
        reported = stoll(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    if (judge.starved || judge.lines > n + 1) return 1;
    cout << reported << "\n";
}
