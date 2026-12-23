// Two phones, teaching version. Find the lowest floor that breaks a phone, losing at most two phones.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    int x = 0;
    while (x * (x + 1) / 2 < n) ++x;                         // the question budget: 1 + 2 + ... + x >= n
    auto breaks = [&](int floor) {
        out << "? " << floor << endl;
        string reply;
        in >> reply;
        return reply == "break";
    };
    int lastSafe = 0, step = x;
    int firstBreak = n + 1;                                  // n + 1 means "nothing has broken yet"
    while (lastSafe < n) {                                   // phase 1: long steps with the first phone
        int floor = min(n, lastSafe + step);
        if (breaks(floor)) { firstBreak = floor; break; }
        lastSafe = floor;
        --step;                                              // one question spent, so the next gap must be shorter
    }
    for (int floor = lastSafe + 1; floor < firstBreak && floor <= n; ++floor)   // phase 2: one floor at a time
        if (breaks(floor)) { firstBreak = floor; break; }
    out << "! " << firstBreak << endl;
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
