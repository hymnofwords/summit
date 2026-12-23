#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
// [region open]
// ways to split people into teams so that the sum over teams of (largest - smallest) is at most x
ll countTeams(vector<int> skill, int x) {
    sort(skill.begin(), skill.end());
    int n = (int)skill.size();
    // ways[open][cost]: open = teams that are still waiting for a stronger member
    vector<vector<ll>> ways(n + 2, vector<ll>(x + 1, 0));
    ways[0][0] = 1;
    for (int i = 0; i < n; ++i) {
        int gap = i ? skill[i] - skill[i - 1] : 0;
        vector<vector<ll>> next(n + 2, vector<ll>(x + 1, 0));
        for (int open = 0; open <= i; ++open)
            for (int cost = 0; cost <= x; ++cost) {
                ll w = ways[open][cost];
                ll c = cost + (ll)open * gap;         // every open team grows by the gap
                if (w == 0 || c > x) continue;
                auto add = [&](int o, ll times) { next[o][c] = (next[o][c] + w * times) % MOD; };
                add(open, 1);                         // a team of one
                add(open + 1, 1);                     // first member of a team that waits
                if (open) add(open, open);            // a middle member: choose the team
                if (open) add(open - 1, open);        // the last member: choose the team, close it
            }
        ways.swap(next);
    }
    ll total = 0;
    for (ll w : ways[0]) total = (total + w) % MOD;   // no team may stay open
    return total;
}
// [endregion]
// [region pairs]
// the same sweep when every team is a pair: open or close, nothing else
ll countPairings(vector<int> skill, int x) {
    sort(skill.begin(), skill.end());
    int n = (int)skill.size();
    vector<vector<ll>> ways(n + 2, vector<ll>(x + 1, 0));
    ways[0][0] = 1;
    for (int i = 0; i < n; ++i) {
        int gap = i ? skill[i] - skill[i - 1] : 0;
        vector<vector<ll>> next(n + 2, vector<ll>(x + 1, 0));
        for (int open = 0; open <= i; ++open)
            for (int cost = 0; cost + (ll)open * gap <= x; ++cost) {
                ll w = ways[open][cost];
                int c = cost + open * gap;
                next[open + 1][c] = (next[open + 1][c] + w) % MOD;
                if (open) next[open - 1][c] = (next[open - 1][c] + w * open) % MOD;
            }
        ways.swap(next);
    }
    ll total = 0;
    for (ll w : ways[0]) total = (total + w) % MOD;
    return total;
}
// [endregion]
int main() {
    int n, x;
    cin >> n >> x;
    vector<int> a(n);
    for (int& v : a) cin >> v;
    cout << countTeams(a, x) << " " << countPairings(a, x) << "\n";
}
