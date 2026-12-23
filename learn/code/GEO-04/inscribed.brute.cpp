#include <bits/stdc++.h>
using namespace std;
using ll = long long;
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
vector<P> readPoints() {
    int n;
    cin >> n;
    vector<P> p(n);
    for (P& q : p) cin >> q.x >> q.y;
    return p;
}
int main() {
    auto h = hull(readPoints());
    int n = h.size();
    vector<array<double, 3>> e;                          // inside distance = a x + b y + c
    for (int i = 0; i < n && n >= 3; ++i) {
        P a = h[i], d = h[(i + 1) % n] - a;
        double len = hypot(d.x, d.y), A = -d.y / len, B = d.x / len;
        e.push_back({A, B, -(A * a.x + B * a.y)});
    }
    double best = 0;
    for (int i = 0; i < (int)e.size(); ++i)
        for (int j = i + 1; j < (int)e.size(); ++j)
            for (int k = j + 1; k < (int)e.size(); ++k) {
                double m[3][4] = {{e[i][0], e[i][1], -1, -e[i][2]}, {e[j][0], e[j][1], -1, -e[j][2]}, {e[k][0], e[k][1], -1, -e[k][2]}};
                bool singular = false;
                for (int c = 0; c < 3 && !singular; ++c) {
                    int p = c;
                    for (int r = c + 1; r < 3; ++r)
                        if (fabs(m[r][c]) > fabs(m[p][c])) p = r;
                    if (fabs(m[p][c]) < 1e-9) { singular = true; break; }
                    swap(m[c], m[p]);
                    for (int r = 0; r < 3; ++r)
                        if (r != c) {
                            double f = m[r][c] / m[c][c];
                            for (int t = c; t < 4; ++t) m[r][t] -= f * m[c][t];
                        }
                }
                if (singular) continue;
                double x = m[0][3] / m[0][0], y = m[1][3] / m[1][1], r = m[2][3] / m[2][2];
                bool ok = r > best;
                for (auto& q : e) ok &= q[0] * x + q[1] * y + q[2] >= r - 1e-7;
                if (ok) best = r;
            }
    printf("%.5f\n", best);
}
