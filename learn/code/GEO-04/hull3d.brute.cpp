#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct V3 { ll x, y, z; };
V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
ll dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
vector<V3> readPoints() {
    int n;
    cin >> n;
    vector<V3> p(n);
    for (V3& q : p) cin >> q.x >> q.y >> q.z;
    return p;
}
int main() {
    auto p = readPoints();
    int n = p.size();
    ll total = 0;
    for (int a = 0; a < n; ++a)                             // every supporting triangle is a face
        for (int b = a + 1; b < n; ++b)
            for (int c = b + 1; c < n; ++c) {
                V3 normal = cross(p[b] - p[a], p[c] - p[a]);
                int above = 0, below = 0;
                for (int d = 0; d < n; ++d) {
                    ll s = dot(normal, p[d] - p[a]);
                    above += s > 0, below += s < 0;
                }
                if (above && below) continue;
                total += llabs(dot(normal, p[a] - p[0]));   // pyramid from point 0
            }
    cout << total << "\n";
}
