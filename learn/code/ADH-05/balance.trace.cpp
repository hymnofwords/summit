#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
static void show(const LocalJudge& judge) {
    printf("| step | who speaks | line |\n|---:|---|---|\n");
    int step = 0;
    for (const string& t : judge.transcript) printf("| %d | %s | `%s` |\n", ++step, t[0] == (char)62 ? "your program" : "the judge", t.substr(2).c_str());
}
// Nine coins, coin 7 is lighter. Weigh a third against a third.
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    int lo = 1, hi = n;
    while (lo < hi) {
        int m = (hi - lo + 3) / 3;
        out << "? " << lo << " " << lo + m << " " << m << endl;
        string verdict;
        in >> verdict;
        if (verdict == "<") hi = lo + m - 1;
        else if (verdict == ">") { lo += m; hi = lo + m - 1; }
        else lo += 2 * m;
    }
    out << "! " << lo << endl;
}
int main() {
    int light = 7;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int a, b, m;
            sscanf(line.c_str() + 2, "%d %d %d", &a, &b, &m);
            long long left = 0, right = 0;
            for (int i = 0; i < m; ++i) { left += (a + i == light) ? 1 : 2; right += (b + i == light) ? 1 : 2; }
            return {left < right ? "<" : left > right ? ">" : "="};
        }
        return {};
    });
    judge.send("9");
    solve(judge.in, judge.out);
    printf("Nine coins, and coin 7 (unknown to the program) is lighter. A question `? a b m` weighs coins a..a+m-1 against b..b+m-1.\n\n");
    show(judge);
    printf("\nTwo weighings, and 3^2 = 9: the number of coins the program can handle in q weighings is exactly 3^q.\n");
}
