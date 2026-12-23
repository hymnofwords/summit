// Fibonacci search: one new question per round, because one old probe lands where it is needed.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    vector<long long> f{1, 2};                               // interval lengths: 1, 2, 3, 5, 8, ...
    while (f.back() < n + 1) f.push_back(f.end()[-1] + f.end()[-2]);
    map<long long, long long> known;
    auto height = [&](long long i) -> long long {
        if (i > n) return -i;                                // imaginary places fall away and cost nothing
        if (!known.count(i)) { out << "? " << i << endl; in >> known[i]; }
        return known[i];
    };
    long long a = 0;                                         // the peak is strictly between a and a + f[k]
    for (int k = static_cast<int>(f.size()) - 1; k > 1; --k) {   // shrink to length 2: one candidate
        long long x = a + f[k] - f[k - 1], y = a + f[k - 1];
        if (height(x) < height(y)) a = x;
    }
    out << "! " << a + 1 << endl;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> h(n);
    for (auto& x : h) cin >> x;                              // hidden heights, >= 0, strictly up then strictly down
    int reported = -1, asked = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int i = stoi(line.substr(2));
            ++asked;
            if (i < 1 || i > n) return {"-1"};
            return {to_string(h[i - 1])};
        }
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    vector<long long> len{1, 2};                             // the theorem: K questions, where L_K >= n + 1
    while (len.back() < n + 1) len.push_back(len.end()[-1] + len.end()[-2]);
    int limit = n > 1 ? static_cast<int>(len.size()) - 1 : 0;
    if (judge.starved || asked > limit) return 1;
    cout << reported << "\n";
}
