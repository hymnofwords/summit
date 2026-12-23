#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// c[k] = min over i + j = k of a[i] + b[j], when BOTH a and b are convex
vector<ll> convexPlusConvex(const vector<ll>& a, const vector<ll>& b) {
    int n = a.size(), m = b.size();
    vector<ll> c{a[0] + b[0]};
    int i = 0, j = 0;
    while (i + 1 < n || j + 1 < m) {
        bool takeA = j + 1 == m || (i + 1 < n && a[i + 1] - a[i] <= b[j + 1] - b[j]);
        if (takeA) ++i;                         // the smaller remaining slope comes first
        else ++j;
        c.push_back(a[i] + b[j]);
    }
    return c;
}
int main() {
    vector<ll> a{4, 1, 3}, b{0, 2, 6};
    auto c = convexPlusConvex(a, b);
    puts("a = 4 1 3 (slopes -3 2), b = 0 2 6 (slopes 2 4).\n\n| k | c[k] | slope taken |\n|:---:|:---:|:---:|");
    for (int k = 0; k < (int)c.size(); ++k)
        printf("| %d | %lld | %s |\n", k, c[k], k ? to_string(c[k] - c[k - 1]).c_str() : "start");
}
