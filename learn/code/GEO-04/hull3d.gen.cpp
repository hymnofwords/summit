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
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(4, 10);
    vector<V3> p;
    while ((int)p.size() < n) {
        V3 q{R(-15, 15), R(-15, 15), R(-15, 15)};
        bool ok = true;
        int m = p.size();
        for (int i = 0; i < m; ++i)
            for (int j = i + 1; j < m; ++j) {
                V3 c = cross(p[j] - p[i], q - p[i]);
                ok &= c.x || c.y || c.z;
                for (int k = j + 1; k < m; ++k) ok &= dot(cross(p[j] - p[i], p[k] - p[i]), q - p[i]) != 0;
            }
        for (int i = 0; i < m; ++i) ok &= p[i].x != q.x || p[i].y != q.y || p[i].z != q.z;
        if (ok) p.push_back(q);
    }
    cout << n << "\n";
    for (V3 q : p) cout << q.x << " " << q.y << " " << q.z << "\n";
}
