#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// count x in [0, N] with no two equal neighbouring digits and digit sum divisible by m
ll countGood(const string& N, int m) {
    int len = N.size();
    map<tuple<int, int, int, bool>, ll> memo;             // position, last digit, sum mod m, started
    function<ll(int, int, int, bool, bool)> go = [&](int i, int last, int rem, bool started, bool tight) -> ll {
        if (i == len) return rem == 0;
        auto key = make_tuple(i, last, rem, started);
        if (!tight) {
            auto it = memo.find(key);
            if (it != memo.end()) return it->second;
        }
        int top = tight ? N[i] - '0' : 9;
        ll total = 0;
        for (int d = 0; d <= top; ++d) {
            if (started && d == last) continue;
            bool now = started || d > 0;                  // leading zeros are not digits of the number
            total += go(i + 1, now ? d : 10, (rem + d) % m, now, tight && d == top);
        }
        if (!tight) memo[key] = total;
        return total;
    };
    return go(0, 10, 0, false, true);
}
// [endregion]
int main() {
    string N;
    int m;
    cin >> N >> m;
    cout << countGood(N, m) << "\n";
}
