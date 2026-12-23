// Two phones, contest version.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    int n, x = 0, lo = 0;
    string r;
    in >> n;
    while (x * (x + 1) / 2 < n) ++x;
    int hi = n + 1;
    auto breaks = [&](int f) { out << "? " << f << endl; in >> r; return r == "break"; };
    for (int s = x; hi > n && lo < n; --s) {
        int f = min(n, lo + s);
        if (breaks(f)) hi = f; else lo = f;
    }
    for (int f = lo + 1; f < hi && f <= n; ++f)
        if (breaks(f)) hi = f;
    out << "! " << hi << endl;
}
// [endregion]

int main() {
    int n, p;                                                // hidden: the lowest floor that breaks (n + 1 = none)
    cin >> n >> p;
    int reported = -1, asked = 0, broken = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int f = stoi(line.substr(2));
            ++asked;
            if (f < 1 || f > n || broken == 2) return {"-1"};
            if (f >= p) { ++broken; return {"break"}; }
            return {"safe"};
        }
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int limit = 0;
    while (limit * (limit + 1) / 2 < n) ++limit;
    if (judge.starved || asked > limit) return 1;
    cout << reported << "\n";
}
