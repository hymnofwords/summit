#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
static void show(const LocalJudge& judge) {
    printf("| step | who speaks | line |\n|---:|---|---|\n");
    int step = 0;
    for (const string& t : judge.transcript) printf("| %d | %s | `%s` |\n", ++step, t[0] == (char)62 ? "your program" : "the judge", t.substr(2).c_str());
}
// The judge speaks first and sends 4, -1, 6 and then 0. After every number your program answers with the running total.
void solve(istream& in, ostream& out) {
    long long total = 0, x;
    while (in >> x && x != 0) {
        total += x;
        out << total << endl;
    }
}
int main() {
    vector<long long> script = {4, -1, 6, 0};
    size_t next = 1;
    LocalJudge judge([&](const string&) -> vector<string> { return {to_string(script[next++])}; });
    judge.send("4");
    solve(judge.in, judge.out);
    printf("This time the judge leads. Your program must answer each number before the judge will send the next one.\n\n");
    show(judge);
    printf("\nThe loop ended when the judge sent 0. If the answer to the first number had stayed in a buffer, the judge would not have sent the second one and both sides would have waited for ever.\n");
}
