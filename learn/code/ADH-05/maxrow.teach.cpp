// Largest number in a hidden row, teaching version, with a pretend judge.
// Hidden input (read from stdin): n, then the n numbers of the row. The solution may ask "? i" for the i-th number
// (at most n questions) and must finish with "! m", where m is the largest number.
#include <iostream>
#include <string>
#include <vector>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;                                                 // the judge speaks first: it tells us n
    long long best = 0;
    for (int i = 1; i <= n; ++i) {
        out << "? " << i << endl;                            // endl sends the line AND flushes
        long long value;
        in >> value;                                         // wait for the judge's reply
        if (i == 1 || value > best) best = value;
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
    if (judge.starved || judge.lines > n + 1) return 1;      // a question too many, or a reply never read
    cout << reported << "\n";
}
