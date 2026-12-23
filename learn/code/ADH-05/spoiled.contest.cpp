// The first spoiled jar, contest version, with a pretend judge.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    int n, lo = 1, hi;
    string s;
    in >> n;
    hi = n + 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        out << "? " << mid << endl;
        in >> s;
        if (s == "spoiled") hi = mid;
        else lo = mid + 1;
    }
    out << "! " << lo << endl;
}
// [endregion]

int main() {
    int n, p;
    cin >> n >> p;
    int reported = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') return {stoi(line.substr(2)) >= p ? "spoiled" : "fresh"};
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int limit = 0;
    for (long long power = 1; power < n + 1; power *= 2) ++limit;
    if (judge.starved || judge.lines > limit + 1) return 1;
    cout << reported << "\n";
}
