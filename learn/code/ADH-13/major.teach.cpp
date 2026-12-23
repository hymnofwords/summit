// More than half of n items share one kind. "? i j" says whether two items match. Name one of that kind.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
int majorityItem(istream& in, ostream& out, int n) {
    mt19937 rng(static_cast<unsigned>(chrono::steady_clock::now().time_since_epoch().count()));
    while (true) {
        const int guess = 1 + static_cast<int>(rng() % n);
        int friends = 1;                                     // the guess agrees with itself
        for (int other = 1; other <= n; ++other) {
            if (other == guess) continue;
            out << "? " << guess << " " << other << endl;
            string reply;
            in >> reply;
            friends += reply == "same";
        }
        if (2 * friends > n) return guess;                   // checked, so never wrong
    }
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<int> kind(n + 1);
    for (int i = 1; i <= n; ++i) cin >> kind[i];
    LocalJudge judge([&](const string& line) -> vector<string> {
        int i, j;
        sscanf(line.c_str() + 2, "%d %d", &i, &j);
        return {kind[i] == kind[j] ? "same" : "different"};
    });
    const int found = majorityItem(judge.in, judge.out, n);
    cout << (judge.starved ? -1 : kind[found]) << "\n";
}
