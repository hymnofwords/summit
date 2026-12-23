// The largest and the second largest in n + ceil(log2 n) - 2 comparisons: a knockout cup with a record book.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    auto beats = [&](int a, int b) {                         // is item a larger than item b?
        out << "? " << a << " " << b << endl;
        string reply;
        in >> reply;
        return reply == ">";
    };
    vector<vector<int>> beaten(n + 1);                       // beaten[w] = everyone w has defeated directly
    vector<int> round(n);
    iota(round.begin(), round.end(), 1);
    while (round.size() > 1) {
        vector<int> next;
        for (size_t i = 0; i + 1 < round.size(); i += 2) {
            int a = round[i], b = round[i + 1];
            if (!beats(a, b)) swap(a, b);                    // now a is the winner
            beaten[a].push_back(b);
            next.push_back(a);
        }
        if (round.size() % 2) next.push_back(round.back());  // odd one out gets a free pass
        round = next;
    }
    int champion = round[0];
    int second = beaten[champion][0];
    for (size_t i = 1; i < beaten[champion].size(); ++i)     // only the champion's victims can be second
        if (beats(beaten[champion][i], second)) second = beaten[champion][i];
    out << "! " << champion << " " << second << endl;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<int> v(n);
    for (int& x : v) cin >> x;                               // hidden distinct values
    string reported;
    int asked = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int a, b;
            sscanf(line.c_str() + 2, "%d %d", &a, &b);
            ++asked;
            if (a < 1 || a > n || b < 1 || b > n || a == b) return {"-1"};
            return {v[a - 1] > v[b - 1] ? ">" : "<"};
        }
        reported = line.substr(2);
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int levels = 0;
    while ((1 << levels) < n) ++levels;
    if (judge.starved || asked > n + levels - 2) return 1;
    cout << reported << "\n";
}
