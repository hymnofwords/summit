// Largest and second largest, contest version: a queue keeps the matches balanced.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    int n;
    string r;
    in >> n;
    auto beats = [&](int a, int b) { out << "? " << a << " " << b << endl; in >> r; return r == ">"; };
    vector<vector<int>> lost(n + 1);
    deque<int> q(n);
    iota(q.begin(), q.end(), 1);
    while (q.size() > 1) {
        int a = q.front(); q.pop_front();
        int b = q.front(); q.pop_front();
        if (!beats(a, b)) swap(a, b);
        lost[a].push_back(b);
        q.push_back(a);
    }
    auto& v = lost[q[0]];
    int s = v[0];
    for (size_t i = 1; i < v.size(); ++i) if (beats(v[i], s)) s = v[i];
    out << "! " << q[0] << " " << s << endl;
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
