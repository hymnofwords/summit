// Ternary search: compare two points a third of the way in from each end.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    map<int, long long> known;                               // never pay twice for the same question
    auto height = [&](int i) {
        if (!known.count(i)) {
            out << "? " << i << endl;
            in >> known[i];
        }
        return known[i];
    };
    int lo = 1, hi = n;                                      // the peak is in lo..hi
    while (hi - lo >= 3) {                                   // with 4 or more places the two probes are distinct
        int m1 = lo + (hi - lo) / 3;
        int m2 = hi - (hi - lo) / 3;
        if (height(m1) < height(m2)) lo = m1 + 1;            // still climbing at m1: the peak is right of m1
        else hi = m2 - 1;                                    // otherwise the peak is left of m2
    }
    int best = lo;
    for (int i = lo + 1; i <= hi; ++i)                       // at most three places remain
        if (height(i) > height(best)) best = i;
    out << "! " << best << endl;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> h(n);
    for (auto& x : h) cin >> x;                              // hidden heights, >= 0, strictly up then strictly down
    int reported = -1, asked = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int i = stoi(line.substr(2));
            ++asked;
            if (i < 1 || i > n) return {"-1"};
            return {to_string(h[i - 1])};
        }
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int limit = 3;                                           // two per round, three at the end
    for (int len = n; len > 3; len -= (len - 1) / 3 + 1) limit += 2;
    if (judge.starved || asked > limit) return 1;
    cout << reported << "\n";
}
