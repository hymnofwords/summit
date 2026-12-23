// The top of the hill, teaching version, with a pretend judge.
// Hidden input (stdin): n and p. A path has n heights that rise strictly up to place p and fall strictly after it. The
// solution may ask "? i" (for 1 <= i < n): the judge answers "up" if the height at i + 1 is higher than at i and "down"
// otherwise. At most q questions, where q is the smallest number with 2^q >= n. It finishes with "! k": the place of the top.
#include <iostream>
#include <string>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    int lo = 1, hi = n;                                      // the top is somewhere in lo..hi
    while (lo < hi) {
        int mid = (lo + hi) / 2;                             // 1 <= mid < n, so the question is allowed
        out << "? " << mid << endl;
        string slope;
        in >> slope;
        if (slope == "up") lo = mid + 1;                     // still climbing at mid: the top is further right
        else hi = mid;                                       // falling after mid: the top is mid or further left
    }
    out << "! " << lo << endl;
}
// [endregion]

int main() {
    int n, p;
    cin >> n >> p;
    int reported = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') return {stoi(line.substr(2)) < p ? "up" : "down"};
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int limit = 0;
    for (long long power = 1; power < n; power *= 2) ++limit;
    if (judge.starved || judge.lines > limit + 1) return 1;
    cout << reported << "\n";
}
