// The first closed door, teaching version, with a pretend judge.
// Hidden input (stdin): n and p. Doors 1..n stand in a row; doors before p are open and door p and every door after it is
// closed (p = n + 1 means that every door is open). The solution may ask "? i" and gets "open" or "closed" (at most n
// questions). It finishes with "! k", where k is the first closed door, or n + 1 if there is none.
#include <iostream>
#include <string>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    int answer = n + 1;                                      // no closed door found yet
    for (int door = 1; door <= n; ++door) {
        out << "? " << door << endl;
        string state;
        in >> state;
        if (state == "closed") { answer = door; break; }     // stop asking: more questions cost more
    }
    out << "! " << answer << endl;                           // the final line must be flushed too
}
// [endregion]

int main() {
    int n, p;
    cin >> n >> p;
    int reported = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') return {stoi(line.substr(2)) < p ? "open" : "closed"};
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    if (judge.starved || judge.lines > n + 1) return 1;
    cout << reported << "\n";
}
