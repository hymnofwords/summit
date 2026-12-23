#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
static void show(const LocalJudge& judge) {
    printf("| step | who speaks | line |\n|---:|---|---|\n");
    int step = 0;
    for (const string& t : judge.transcript) printf("| %d | %s | `%s` |\n", ++step, t[0] == (char)62 ? "your program" : "the judge", t.substr(2).c_str());
}
// Ten places, the top is at place 7.
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    int lo = 1, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        out << "? " << mid << endl;
        string slope;
        in >> slope;
        if (slope == "up") lo = mid + 1;
        else hi = mid;
    }
    out << "! " << lo << endl;
}
int main() {
    int p = 7;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') return {stoi(line.substr(2)) < p ? "up" : "down"};
        return {};
    });
    judge.send("10");
    solve(judge.in, judge.out);
    printf("Ten places; the top is at place 7 (unknown to the program). `? i` says whether the path climbs between place i and place i + 1.\n\n");
    show(judge);
    printf("\nFour questions: the candidates went 10, 5, 3, 2, 1, and ceil(log2 10) = 4.\n");
}
