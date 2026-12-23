#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region euclid]
// two piles; a move takes a positive multiple of the smaller pile from the larger one
bool euclidWins(ll a, ll b) {
    if (a > b) swap(a, b);
    if (a == 0) return false;                         // the previous player emptied a pile
    if (b / a >= 2) return true;                      // enough room to choose who gets the next pair
    return !euclidWins(b - a, a);                     // only one move exists
}
// [endregion]
// [region wythoff]
// two piles; take any number from one pile, or the same number from both
bool wythoffWins(ll a, ll b) {
    if (a > b) swap(a, b);
    ll d = b - a;
    // smaller pile of the losing pair with difference d: floor(d * (1 + sqrt 5) / 2), in whole numbers
    __int128 five = (__int128)5 * d * d;
    ll root = (ll)sqrtl((long double)five);
    while ((__int128)root * root > five) --root;
    while ((__int128)(root + 1) * (root + 1) <= five) ++root;
    return a != (d + root) / 2;
}
// [endregion]
// [region moore]
// take any positive amounts from at least one and at most k piles
bool mooreWins(const vector<ll>& pile, int k) {
    for (int b = 0; b < 40; ++b) {
        int ones = 0;
        for (ll p : pile) ones += p >> b & 1;
        if (ones % (k + 1) != 0) return true;
    }
    return false;
}
// [endregion]
// [region kayles]
// a row of n pins; one ball removes one pin or two neighbours, and may split the row
vector<int> kayles(int n) {
    vector<int> grundy(n + 1, 0);
    for (int len = 1; len <= n; ++len) {
        vector<char> seen(64, 0);
        for (int hit = 1; hit <= 2; ++hit)
            for (int left = 0; left + hit <= len; ++left) seen[grundy[left] ^ grundy[len - hit - left]] = 1;
        while (seen[grundy[len]]) ++grundy[len];
    }
    return grundy;
}
// [endregion]
// [region stalks]
// green Hackenbush on a tree standing on vertex 0: cut an edge, all that hangs on it falls
int treeValue(const vector<vector<int>>& child, int v) {
    int value = 0;
    for (int c : child[v]) value ^= treeValue(child, c) + 1;
    return value;
}
// [endregion]
int main() {
    ll a, b;
    int k, piles, pins, n;
    cin >> a >> b >> k >> piles;
    vector<ll> p(piles);
    for (ll& x : p) cin >> x;
    cin >> pins >> n;
    vector<vector<int>> child(n);
    for (int i = 1; i < n; ++i) {
        int up;
        cin >> up;
        child[up].push_back(i);
    }
    cout << euclidWins(a, b) << " " << wythoffWins(a, b) << " " << mooreWins(p, k) << " " << kayles(pins)[pins] << " "
         << treeValue(child, 0) << "\n";
}
