// Find a number from 1..n with yes/no questions when the judge may lie at most once.
#include <bits/stdc++.h>
#include "judge.h"
#include "liar.hpp"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    Ledger ledger(n);
    const int budget = n == 1 ? 0 : countingBound(n) + 1;    // one spare question covers rounding
    for (int asked = 0; ledger.alive() > 1; ++asked) {
        const int m = chooseThreshold(ledger, budget - asked);
        out << "? " << m << endl;                            // is the secret <= m?
        string reply;
        in >> reply;
        ledger.apply(m, reply == "yes");
    }
    out << "! " << ledger.survivor() << endl;
}
// [endregion]

int main() {
    int n, secret, lieAt;
    cin >> n >> secret >> lieAt;                             // lieAt = 0: the judge never lies
    int asked = 0, answer = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            bool yes = secret <= stoi(line.substr(2));
            if (++asked == lieAt) yes = !yes;
            return {yes ? "yes" : "no"};
        }
        answer = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    const int budget = n == 1 ? 0 : countingBound(n) + 1;
    cout << answer << (!judge.starved && asked <= budget ? " ok" : " over") << "\n";
}
