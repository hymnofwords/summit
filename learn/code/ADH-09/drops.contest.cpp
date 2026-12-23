// k phones, contest version: one array, updated in place, rebuilt per step from binomials.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region snippet]
void solve(istream& in, ostream& out) {
    int n, k;
    in >> n >> k;
    auto reach = [&](int t, int e) {                         // C(t,1) + ... + C(t,e), capped at n
        long long sum = 0, c = 1;
        for (int i = 1; i <= min(e, t) && sum < n; ++i) { c = c * (t - i + 1) / i; sum += c; }
        return static_cast<int>(min<long long>(sum, n));
    };
    int t = 0, lo = 1, hi = n + 1;
    while (reach(t, k) < n) ++t;
    for (string r; lo < hi;) {
        int f = min(hi - 1, lo + reach(--t, k - 1));
        out << "? " << f << endl;
        in >> r;
        if (r == "break") hi = f, --k;
        else lo = f + 1;
    }
    out << "! " << lo << endl;
}
// [endregion]

int main() {
    int n, k, p;
    cin >> n >> k >> p;
    int reported = -1, asked = 0, broken = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int f = stoi(line.substr(2));
            ++asked;
            if (f < 1 || f > n || broken == k) return {"-1"};
            if (f >= p) { ++broken; return {"break"}; }
            return {"safe"};
        }
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n) + " " + to_string(k));
    solve(judge.in, judge.out);
    // the limit: the smallest t with C(t,1) + ... + C(t,k) >= n, counted here from binomials
    int limit = 0;
    for (long long total = 0; total < n;) {
        ++limit;
        total = 0;
        long long c = 1;
        for (int i = 1; i <= min(k, limit) && total < n; ++i) { c = c * (limit - i + 1) / i; total += c; }
    }
    if (judge.starved || asked > limit) return 1;
    cout << reported << "\n";
}
