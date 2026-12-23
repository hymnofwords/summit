// The light coin, teaching version, with a pretend judge.
// Hidden input (stdin): n and L. Coins 1..n look the same; coin L is lighter than the others. The solution may ask
// "? a b m": the judge puts coins a..a+m-1 on the left pan and coins b..b+m-1 on the right pan (the ranges do not
// overlap) and answers "<" if the left pan is lighter, ">" if the right pan is lighter and "=" if they weigh the same.
// At most q weighings, where q is the smallest number with 3^q >= n. The solution finishes with "! k".
#include <iostream>
#include <string>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    int lo = 1, hi = n;                                      // the light coin is somewhere in lo..hi
    while (lo < hi) {
        int size = hi - lo + 1;
        int m = (size + 2) / 3;                              // a third of the candidates, rounded up
        out << "? " << lo << " " << lo + m << " " << m << endl;
        string verdict;
        in >> verdict;
        if (verdict == "<") hi = lo + m - 1;                 // the left pan is lighter: the coin is in the left third
        else if (verdict == ">") { lo = lo + m; hi = lo + m - 1; }   // the coin is in the right third
        else lo = lo + 2 * m;                                // balance: the coin is in the third that stayed off
    }
    out << "! " << lo << endl;
}
// [endregion]

int main() {
    int n, light;
    cin >> n >> light;
    int reported = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int a, b, m;
            sscanf(line.c_str() + 2, "%d %d %d", &a, &b, &m);
            long long left = 0, right = 0;
            for (int i = 0; i < m; ++i) {
                left += (a + i == light) ? 1 : 2;
                right += (b + i == light) ? 1 : 2;
            }
            return {left < right ? "<" : left > right ? ">" : "="};
        }
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int limit = 0;
    for (long long power = 1; power < n; power *= 3) ++limit;
    if (judge.starved || judge.lines > limit + 1) return 1;
    cout << reported << "\n";
}
