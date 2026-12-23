// The simpler plan: halve, ask every question twice, and ask a third time when the two replies differ.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
int findWithOneLie(istream& in, ostream& out, int n) {       // at most 2*ceil(log2 n) + 1 questions
    auto ask = [&](int m) {
        out << "? " << m << endl;
        string reply;
        in >> reply;
        return reply == "yes";
    };
    int lo = 1, hi = n;
    while (lo < hi) {
        const int mid = lo + (hi - lo) / 2;
        const bool first = ask(mid), second = ask(mid);
        const bool truth = first == second ? first : ask(mid);   // two agreeing replies cannot both be lies
        if (truth) hi = mid; else lo = mid + 1;
    }
    return lo;
}
// [endregion]

int main() {
    int n, secret, lieAt;
    cin >> n >> secret >> lieAt;
    int asked = 0, halvings = 0;
    while ((1 << halvings) < n) ++halvings;
    LocalJudge judge([&](const string& line) -> vector<string> {
        bool yes = secret <= stoi(line.substr(2));
        if (++asked == lieAt) yes = !yes;
        return {yes ? "yes" : "no"};
    });
    const int answer = findWithOneLie(judge.in, judge.out, n);
    cout << answer << (!judge.starved && asked <= 2 * halvings + 1 ? " ok" : " over") << "\n";
}
