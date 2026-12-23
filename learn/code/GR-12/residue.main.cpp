#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = LLONG_MAX / 4;
// [region residue]
// first[r] = smallest amount that can be paid with the coins and leaves remainder r modulo coins[0]
vector<ll> firstAmounts(const vector<ll>& coins) {
    ll m = coins[0];                                  // any coin works; the smallest gives the smallest graph
    vector<ll> first(m, INF);
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<>> pq;
    pq.push({first[0] = 0, 0});
    while (!pq.empty()) {
        auto [d, r] = pq.top();
        pq.pop();
        if (d != first[r]) continue;
        for (ll c : coins) {
            ll to = (r + c) % m;
            if (d + c < first[to]) pq.push({first[to] = d + c, to});
        }
    }
    return first;
}
bool payable(const vector<ll>& first, ll x) { return first[x % (ll)first.size()] <= x; }
// [endregion]
// [region gaps]
// (largest amount that cannot be paid, how many cannot be paid); (-1, -1) if there are infinitely many
pair<ll, ll> gaps(const vector<ll>& first) {
    ll m = (ll)first.size(), largest = -1, count = 0;
    for (ll r = 0; r < m; ++r) {
        if (first[r] == INF) return {-1, -1};
        largest = max(largest, first[r] - m);         // the last failure in this remainder class
        count += first[r] / m;                        // r, r + m, ... below first[r]
    }
    return {largest, count};
}
// [endregion]
// [region digits]
// smallest positive multiple of m whose digits all come from the given sorted digits; "-1" if none
string smallestMultiple(int m, const string& digits) {
    vector<int> from(m, -2);                          // -2 = not reached, -1 = first digit
    vector<char> by(m);
    queue<int> q;
    auto reach = [&](int r, int parent, char d) {
        if (from[r] == -2) from[r] = parent, by[r] = d, q.push(r);
    };
    for (char d : digits) if (d != '0') reach((d - '0') % m, -1, d);
    while (!q.empty() && from[0] == -2) {
        int r = q.front();
        q.pop();
        for (char d : digits) reach((r * 10 + d - '0') % m, r, d);
    }
    if (from[0] == -2) return "-1";
    string out;
    for (int r = 0; r != -1; r = from[r]) {
        out += by[r];
        if (from[r] == 0) break;
    }
    reverse(out.begin(), out.end());
    return out;
}
// [endregion]
int main() {
    int k, q, m;
    cin >> k;
    vector<ll> coins(k);
    for (ll& c : coins) cin >> c;
    vector<ll> first = firstAmounts(coins);
    cin >> q;
    while (q--) {
        ll x;
        cin >> x;
        cout << (payable(first, x) ? "YES" : "NO") << " ";
    }
    auto [largest, count] = gaps(first);
    string digits;
    cin >> m >> digits;
    cout << "\n" << largest << " " << count << "\n" << smallestMultiple(m, digits) << "\n";
}
