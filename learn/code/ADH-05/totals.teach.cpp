// Running totals, teaching version, with a pretend judge.
// The judge speaks first and sends whole numbers, one per line, in turn. After each number the solution must answer
// with the sum of all numbers received so far, before the judge sends the next one. The conversation ends when the
// judge sends 0 (the solution sends nothing for the 0).
// Hidden input (stdin): the numbers the judge will send, ending with 0.
#include <iostream>
#include <string>
#include <vector>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    long long total = 0, x;
    while (in >> x && x != 0) {                              // read until the sentinel 0 (or until the judge hangs up)
        total += x;
        out << total << endl;                                // answer at once; the judge is waiting for it
    }
}
// [endregion]

int main() {
    vector<long long> script;
    long long x;
    while (cin >> x) script.push_back(x);                    // the last one is 0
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
