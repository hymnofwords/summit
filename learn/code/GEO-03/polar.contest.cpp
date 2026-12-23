#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Point { ll x, y; };
// counter-clockwise from the positive x-axis, nearer first on the same ray; the origin is excluded
void sortByAngle(vector<Point>& p) {
    auto lower = [](Point a) { return a.y < 0 || (a.y == 0 && a.x < 0); };    // second half of the turn
    sort(p.begin(), p.end(), [&](Point a, Point b) {
        if (lower(a) != lower(b)) return lower(b);
        ll c = a.x * b.y - a.y * b.x;
        if (c != 0) return c > 0;
        return a.x * a.x + a.y * a.y < b.x * b.x + b.y * b.y;
    });
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto& a : p) cin >> a.x >> a.y;
    sortByAngle(p);
    for (auto a : p) cout << a.x << " " << a.y << "\n";
}
