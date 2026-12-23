// Both extremes of a hidden list in ceil(3n/2) - 2 comparisons.
#include <bits/stdc++.h>
#include "judge.h"
#include "minmax.hpp"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    const auto [low, high] = minAndMax(n, [&](int i, int j) {
        out << "? " << i + 1 << " " << j + 1 << endl;
        char reply;
        in >> reply;
        return reply == '<';
    });
    out << "! " << low + 1 << " " << high + 1 << endl;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& v : a) cin >> v;
    int asked = 0;
    string answer;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '!') { answer = line.substr(2); return {}; }
        int i, j;
        sscanf(line.c_str() + 2, "%d %d", &i, &j);
        ++asked;
        return {a[i - 1] < a[j - 1] ? "<" : ">"};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    cout << answer << " " << asked << "\n";
}
