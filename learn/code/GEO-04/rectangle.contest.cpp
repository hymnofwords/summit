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
// smallest area of a rectangle, at any angle, that contains every point
double minRectangle(const vector<P>& pts) {
    vector<P> h = hull(pts);
    int n = h.size();
    if (n < 3) return 0;
    double best = 1e18;
    auto nx = [&](int i) { return (i + 1) % n; };
    int right = 1, top = 1, left = 1;
    for (int i = 0; i < n; ++i) {
        P e = h[nx(i)] - h[i];
        while (dot(e, h[nx(right)] - h[right]) > 0) right = nx(right);        // farthest along the edge
        if (i == 0) top = right;
        while (cross(e, h[nx(top)] - h[top]) > 0) top = nx(top);              // farthest from the edge
        if (i == 0) left = top;
        while (dot(e, h[nx(left)] - h[left]) < 0) left = nx(left);            // farthest backwards
        double width = dot(e, h[right] - h[left]), height = cross(e, h[top] - h[i]);
        best = min(best, width * height / dot(e, e));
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
    printf("%.6f\n", minRectangle(readPoints()));
}
