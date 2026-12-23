#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
bool operator<(P a, P b) { return a.x != b.x ? a.x < b.x : a.y < b.y; }
bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }
// positive when d is inside the circle through a, b, c given counter-clockwise; exact
bool inCircle(P a, P b, P c, P d) {
    P u = a - d, v = b - d, w = c - d;
    return (__int128)dot(u, u) * cross(v, w) + (__int128)dot(v, v) * cross(w, u) + (__int128)dot(w, w) * cross(u, v) > 0;
}
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(3, 9);
    vector<P> p;
    while ((int)p.size() < n) {                             // no three on a line, no four on a circle
        P q{R(-30, 30), R(-30, 30)};
        bool ok = true;
        int m = p.size();
        for (int i = 0; i < m; ++i) {
            ok &= !(p[i] == q);
            for (int j = i + 1; j < m; ++j) {
                ok &= cross(p[j] - p[i], q - p[i]) != 0;
                for (int k = j + 1; k < m; ++k) {
                    P u = p[i] - q, v = p[j] - q, w = p[k] - q;
                    ok &= dot(u, u) * cross(v, w) + dot(v, v) * cross(w, u) + dot(w, w) * cross(u, v) != 0;
                }
            }
        }
        if (ok) p.push_back(q);
    }
    cout << n << "\n";
    for (P q : p) cout << q.x << " " << q.y << "\n";
}
