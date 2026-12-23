#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Point { ll x, y; };
int main() {
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto& a : p) cin >> a.x >> a.y;
    auto key = [](Point a) {
        double t = atan2((double)a.y, (double)a.x);
        if (t < 0) t += 2 * acos(-1.0);
        return pair(t, a.x * a.x + a.y * a.y);
    };
    sort(p.begin(), p.end(), [&](Point a, Point b) { return key(a) < key(b); });
    for (auto a : p) cout << a.x << " " << a.y << "\n";
}
