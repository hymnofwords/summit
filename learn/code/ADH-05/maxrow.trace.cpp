#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
static void show(const LocalJudge& judge) {
    printf("| step | who speaks | line |\n|---:|---|---|\n");
    int step = 0;
    for (const string& t : judge.transcript) printf("| %d | %s | `%s` |\n", ++step, t[0] == (char)62 ? "your program" : "the judge", t.substr(2).c_str());
}
// The row 6 2 9 4: the largest number by asking for every place in turn.
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    long long best = 0;
    for (int i = 1; i <= n; ++i) {
        out << "? " << i << endl;
        long long value;
        in >> value;
        if (i == 1 || value > best) best = value;
    }
    out << "! " << best << endl;
}
int main() {
    vector<long long> row = {6, 2, 9, 4};
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') return {to_string(row[stoi(line.substr(2)) - 1])};
        return {};
    });
    judge.send("4");
    solve(judge.in, judge.out);
    printf("The hidden row is 6 2 9 4. Reading the conversation from the top: the judge sends n, your program asks, the judge answers, until the final line.\n\n");
    show(judge);
    printf("\nFlushes by your program: %d. Lines the judge received: %d. It never had to wait for a question that was still in a buffer.\n", judge.flushes, judge.lines);
}
