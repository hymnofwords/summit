// The first spoiled jar, teaching version, with a pretend judge.
// Hidden input (stdin): n and p. Jars 1..n stand in a row. Jars before p are fresh and jar p and every jar after it are
// spoiled (p = n + 1 means that all are fresh). The solution may ask "? i" and gets "fresh" or "spoiled". At most q
// questions, where q is the smallest number with 2^q >= n + 1. It finishes with "! k": the first spoiled jar, or n + 1.
#include <iostream>
#include <string>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    int lo = 1, hi = n + 1;                                  // the answer is somewhere in lo..hi (n + 1 = none spoiled)
    while (lo < hi) {
        int mid = (lo + hi) / 2;                             // always <= n: mid < hi <= n + 1
        out << "? " << mid << endl;
        string state;
        in >> state;
        if (state == "spoiled") hi = mid;                    // jar mid is spoiled: the first spoiled jar is mid or earlier
        else lo = mid + 1;                                   // jar mid is fresh: the first spoiled jar is later
    }
    out << "! " << lo << endl;
}
// [endregion]

int main() {
    int n, p;
    cin >> n >> p;
    int reported = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') return {stoi(line.substr(2)) >= p ? "spoiled" : "fresh"};
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int limit = 0;
    for (long long power = 1; power < n + 1; power *= 2) ++limit;
    if (judge.starved || judge.lines > limit + 1) return 1;
    cout << reported << "\n";
}
