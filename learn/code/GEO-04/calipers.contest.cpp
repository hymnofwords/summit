#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
bool operator<(P a, P b) { return a.x != b.x ? a.x < b.x : a.y < b.y; }
bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }
vector<P> hull(vector<P> p) {                     // counter-clockwise, no collinear corners
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() < 3) return p;
    vector<P> h;
    for (int phase = 0; phase < 2; ++phase) {
        size_t start = h.size();
        for (P q : p) {
            while (h.size() >= start + 2 && cross(h.back() - h[h.size() - 2], q - h[h.size() - 2]) <= 0) h.pop_back();
            h.push_back(q);
        }
        h.pop_back();
        reverse(p.begin(), p.end());
    }
    return h;
}
// largest squared distance between two of the points: walk antipodal pairs
ll diameter2(const vector<P>& pts) {
    vector<P> h = hull(pts);
    int n = h.size();
    auto d2 = [&](int i, int j) { P v = h[i] - h[j]; return dot(v, v); };
    if (n < 3) return n == 2 ? d2(0, 1) : 0;
    ll best = 0;
    for (int i = 0, j = 1; i < n; ++i) {
        int ni = (i + 1) % n;
        while (cross(h[ni] - h[i], h[(j + 1) % n] - h[j]) > 0) j = (j + 1) % n;   // farthest from edge i
        best = max({best, d2(i, j), d2(ni, j)});
    }
    return best;
}
// [endregion]
vector<P> readPoints() {
    int n;
    cin >> n;
    vector<P> p(n);
    for (P& q : p) cin >> q.x >> q.y;
    return p;
}
int main() {
    cout << diameter2(readPoints()) << "\n";
}
