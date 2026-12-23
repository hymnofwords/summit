#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
// [region squares]
// number of non-empty choices of positions whose product is a perfect square; values up to 5000
ll squareChoices(const vector<int>& a) {
    static const array<int, 19> small{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67};
    array<int, 19> basis{};                           // rows without a large prime
    map<int, int> owner;                              // large prime -> the first row that contains it
    int rank = 0;
    for (int v : a) {
        int row = 0;
        for (int i = 0; i < 19; ++i)
            while (v % small[i] == 0) v /= small[i], row ^= 1 << i;
        if (v > 1) {                                  // what is left is one prime above 70
            auto [it, isNew] = owner.try_emplace(v, row);
            if (isNew) { ++rank; continue; }
            row ^= it->second;                        // the large prime cancels
        }
        for (int i = 18; i >= 0 && row; --i)
            if (row >> i & 1) {
                if (!basis[i]) { basis[i] = row, ++rank; break; }
                row ^= basis[i];
            }
    }
    ll ways = 1;
    for (int i = rank; i < (int)a.size(); ++i) ways = ways * 2 % MOD;   // 2^(n - rank)
    return (ways + MOD - 1) % MOD;
}
// [endregion]
// [region dinner]
// two people take disjoint sets from 2..n so that no number of one shares a prime with a number of the other
ll coprimeDinners(int n, ll mod) {
    const array<int, 8> small{2, 3, 5, 7, 11, 13, 17, 19};   // for n <= 500 at most one prime is above 22
    vector<pair<int, int>> dish;                      // (large prime or 1, mask of small primes)
    for (int v = 2; v <= n; ++v) {
        int rest = v, mask = 0;
        for (int i = 0; i < 8; ++i) while (rest % small[i] == 0) rest /= small[i], mask |= 1 << i;
        dish.push_back({rest, mask});
    }
    sort(dish.begin(), dish.end());
    using Table = vector<array<ll, 256>>;
    Table both(256), one, two;
    both[0][0] = 1;
    for (size_t i = 0; i < dish.size(); ++i) {
        auto [large, mask] = dish[i];
        if (i == 0 || large == 1 || large != dish[i - 1].first) one = two = both;   // a new group starts
        for (int x = 255; x >= 0; --x)
            for (int y = 255; y >= 0; --y) {
                if (x & y) continue;
                if (!(mask & y) && one[x][y]) one[x | mask][y] = (one[x | mask][y] + one[x][y]) % mod;
                if (!(mask & x) && two[x][y]) two[x][y | mask] = (two[x][y | mask] + two[x][y]) % mod;
            }
        if (i + 1 == dish.size() || large == 1 || large != dish[i + 1].first)
            for (int x = 0; x < 256; ++x)
                for (int y = 0; y < 256; ++y)         // "nobody eats from this group" is in both tables
                    both[x][y] = (one[x][y] + two[x][y] + mod - both[x][y]) % mod;
    }
    ll total = 0;
    for (auto& row : both) for (ll w : row) total = (total + w) % mod;
    return total;
}
// [endregion]
int main() {
    int n, m;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cin >> m;
    cout << squareChoices(a) << " " << coprimeDinners(m, MOD) << "\n";
}
