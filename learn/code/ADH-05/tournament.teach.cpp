// Smallest number by comparisons, teaching version, with a pretend judge.
// Hidden input (stdin): n, then n different numbers. The solution may ask "? i j": the judge answers 1 if the i-th number
// is smaller than the j-th number and 0 otherwise. At most n - 1 questions. The solution finishes with "! k", where k is
// the position (counted from 1) of the smallest number.
#include <iostream>
#include <string>
#include <vector>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    int champion = 1;                                        // position of the smallest number seen so far
    for (int challenger = 2; challenger <= n; ++challenger) {
        out << "? " << challenger << " " << champion << endl;
        int smaller;
        in >> smaller;                                       // 1 means: the challenger is smaller than the champion
        if (smaller == 1) champion = challenger;
    }
    out << "! " << champion << endl;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    int reported = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int i, j;
            sscanf(line.c_str() + 2, "%d %d", &i, &j);
            return {a[i - 1] < a[j - 1] ? "1" : "0"};
        }
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    if (judge.starved || judge.lines > n) return 1;          // n - 1 questions and the answer line
    cout << reported << "\n";
}
