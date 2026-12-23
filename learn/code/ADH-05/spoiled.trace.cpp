#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
static void show(const LocalJudge& judge) {
    printf("| step | who speaks | line |\n|---:|---|---|\n");
    int step = 0;
    for (const string& t : judge.transcript) printf("| %d | %s | `%s` |\n", ++step, t[0] == (char)62 ? "your program" : "the judge", t.substr(2).c_str());
}
// Thirteen jars, the first spoiled jar is number 9.
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    int lo = 1, hi = n + 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        out << "? " << mid << endl;
        string state;
        in >> state;
        if (state == "spoiled") hi = mid;
        else lo = mid + 1;
    }
    out << "! " << lo << endl;
}
int main() {
    int p = 9;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') return {stoi(line.substr(2)) >= p ? "spoiled" : "fresh"};
        return {};
    });
    judge.send("13");
    solve(judge.in, judge.out);
    printf("Thirteen jars; the first spoiled jar is number 9 (unknown to the program).\n\n");
    show(judge);
    printf("\nFour questions. The answer can be any of 14 places (13 jars, or none spoiled), and 2^4 = 16 is at least 14.\n");
}
