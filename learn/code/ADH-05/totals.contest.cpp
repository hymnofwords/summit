// Running totals, contest version, with a pretend judge.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    long long total = 0, x;
    while (in >> x && x) {
        total += x;
        out << total << endl;
    }
}
// [endregion]

int main() {
    vector<long long> script;
    long long x;
    while (cin >> x) script.push_back(x);
    size_t next = 1;
    LocalJudge judge([&](const string&) -> vector<string> {
        return {next < script.size() ? to_string(script[next++]) : "0"};
    });
    judge.send(to_string(script[0]));
    solve(judge.in, judge.out);
    if (judge.starved && script.back() != 0) return 1;
    for (const string& t : judge.transcript)
        if (t[0] == '>') cout << t.substr(2) << "\n";
}
