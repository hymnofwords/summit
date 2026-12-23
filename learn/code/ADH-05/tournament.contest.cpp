// Smallest number by comparisons, contest version, with a pretend judge.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    int n, best = 1, r;
    in >> n;
    for (int i = 2; i <= n; ++i) {
        out << "? " << i << " " << best << endl;
        in >> r;
        if (r) best = i;
    }
    out << "! " << best << endl;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    int reported = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int i, j;
            sscanf(line.c_str() + 2, "%d %d", &i, &j);
            return {a[i - 1] < a[j - 1] ? "1" : "0"};
        }
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    if (judge.starved || judge.lines > n) return 1;
    cout << reported << "\n";
}
