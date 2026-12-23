#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// can these be the win counts of a round robin with no draws? (Landau's theorem)
bool isScoreList(vector<ll> wins) {
    sort(wins.begin(), wins.end());
    ll sum = 0, n = wins.size();
    for (ll k = 1; k <= n; ++k) {
        sum += wins[k - 1];
        if (sum < k * (k - 1) / 2) return false;      // the k weakest already play that many games
    }
    return sum == n * (n - 1) / 2;                    // every game has exactly one winner
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> w(n);
    for (ll& x : w) cin >> x;
    cout << (isScoreList(w) ? "YES" : "NO") << "\n";
}
