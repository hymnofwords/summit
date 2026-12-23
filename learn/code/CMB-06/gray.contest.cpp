#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// all n-bit numbers, starting at s, each differing from the next in exactly one bit (also around the end)
vector<int> grayFrom(int n, int s) {
    vector<int> out(1 << n);
    for (int i = 0; i < (1 << n); ++i) out[i] = s ^ i ^ (i >> 1);
    return out;
}
int grayRank(int g) {                                           // inverse of i ^ (i >> 1)
    int i = 0;
    for (; g; g >>= 1) i ^= g;
    return i;
}
// [endregion]
int main() {
    int n, s, g;
    cin >> n >> s >> g;
    for (int x : grayFrom(n, s)) cout << x << " ";
    cout << "\n" << grayRank(g) << "\n";
}
