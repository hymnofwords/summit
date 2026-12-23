// The person everyone knows and who knows nobody: eliminate, then check.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    auto knows = [&](int a, int b) {
        out << "? " << a << " " << b << endl;
        string reply;
        in >> reply;
        return reply == "yes";
    };
    int candidate = 1;
    for (int other = 2; other <= n; ++other)                 // every question removes one of the two people
        if (knows(candidate, other)) candidate = other;      // candidate knows someone: not the keyholder
    bool good = true;                                        // survival proves nothing yet, so check
    for (int other = 1; other <= n && good; ++other) {
        if (other == candidate) continue;
        if (knows(candidate, other) || !knows(other, candidate)) good = false;
    }
    out << "! " << (good ? candidate : -1) << endl;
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
