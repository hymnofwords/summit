// The secret word, contest version, with a pretend judge.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out, int n) {
    string base(n, 'a'), s(n, 'b');
    int total, got, seen = 0;
    out << "? " << base << endl;
    in >> total;
    for (int i = 0; i + 1 < n; ++i) {
        string w = base;
        w[i] = 'b';
        out << "? " << w << endl;
        in >> got;
        if (got == total - 1) s[i] = 'a', ++seen;
    }
    if (total > seen) s[n - 1] = 'a';
    out << "! " << s << endl;
}
// [endregion]

int main() {
    string secret;
    cin >> secret;
    int n = (int)secret.size();
    string reported;
    LocalJudge judge([&](const string& line) -> vector<string> {
        string word = line.substr(2);
        if (line[0] == '?') {
            int same = 0;
            for (int i = 0; i < n; ++i) same += word[i] == secret[i];
            return {to_string(same)};
        }
        reported = word;
        return {};
    });
    solve(judge.in, judge.out, n);
    if (judge.starved || judge.lines > n + 1) return 1;
    cout << reported << "\n";
}
