// A hidden permutation of 1..n; "? i j" replies |p[i] - p[j]|. Recover it in at most 2n - 3 questions.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
vector<int> recover(istream& in, ostream& out, int n) {
    auto ask = [&](int i, int j) {
        out << "? " << i << " " << j << endl;
        int d;
        in >> d;
        return d;
    };
    vector<int> fromOne(n + 1, 0);
    for (int i = 2; i <= n; ++i) fromOne[i] = ask(1, i);
    int end = 1;                                             // farthest from position 1 holds 1 or n
    for (int i = 2; i <= n; ++i)
        if (fromOne[i] > fromOne[end]) end = i;
    vector<int> value(n + 1, 1);                             // pretend the end value is 1
    for (int i = 1; i <= n; ++i)
        if (i != end) value[i] = 1 + (i == 1 ? fromOne[end] : ask(end, i));
    value.erase(value.begin());
    if (n > 1 && value[0] > value[1])                        // p and n+1-p give identical replies
        for (int& v : value) v = n + 1 - v;
    return value;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) cin >> p[i];
    int asked = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        int i, j;
        sscanf(line.c_str() + 2, "%d %d", &i, &j);
        ++asked;
        return {to_string(abs(p[i] - p[j]))};
    });
    for (int v : recover(judge.in, judge.out, n)) cout << v << " ";
    cout << (!judge.starved && asked <= max(0, 2 * n - 3) ? "ok" : "over") << "\n";
}
