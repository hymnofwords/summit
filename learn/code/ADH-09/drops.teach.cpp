// k phones. Table reach[t][k] = how many floors t drops and k phones can settle.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n, k;
    in >> n >> k;
    vector<vector<int>> reach(1, vector<int>(k + 1, 0));     // reach[0][*] = 0: no drops, no floors
    while (reach.back()[k] < n) {                            // add rows until n floors are covered
        const vector<int> prev = reach.back();
        vector<int> row(k + 1, 0);
        for (int e = 1; e <= k; ++e)                         // below (if it breaks) + above (if safe) + this floor
            row[e] = min(n, prev[e - 1] + prev[e] + 1);
        reach.push_back(row);
    }
    int lo = 1, hi = n + 1;                                  // the answer is in lo..hi
    int t = static_cast<int>(reach.size()) - 1, e = k;
    while (lo < hi) {
        int floor = min(hi - 1, lo + reach[t - 1][e - 1]);   // leave only what a break can still handle below
        out << "? " << floor << endl;
        string reply;
        in >> reply;
        --t;
        if (reply == "break") { hi = floor; --e; }
        else lo = floor + 1;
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
