#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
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
// six times the volume of the convex hull of points, no four on one plane: add them one by one
ll hullVolume6(const vector<V3>& p) {
    auto side = [&](array<int, 3> f, int q) {               // positive: q sees the face from outside
        return dot(cross(p[f[1]] - p[f[0]], p[f[2]] - p[f[0]]), p[q] - p[f[0]]);
    };
    vector<array<int, 3>> faces;
    for (int skip = 0; skip < 4; ++skip) {                 // the first tetrahedron, faces outward
        array<int, 3> f{(skip + 1) % 4, (skip + 2) % 4, (skip + 3) % 4};
        if (side(f, skip) > 0) swap(f[1], f[2]);
        faces.push_back(f);
    }
    for (int q = 4; q < (int)p.size(); ++q) {
        set<pair<int, int>> edges;                         // directed edges of visible faces
        vector<array<int, 3>> keep;
        for (auto& f : faces)
            if (side(f, q) > 0)
                for (int e = 0; e < 3; ++e) edges.insert({f[e], f[(e + 1) % 3]});
            else keep.push_back(f);
        for (auto [u, v] : edges)
            if (!edges.count({v, u})) keep.push_back({u, v, q});   // cone over the horizon
        faces = keep;
    }
    ll volume = 0;
    for (auto& f : faces) volume += dot(p[f[0]], cross(p[f[1]], p[f[2]]));
    return volume;
}
// [endregion]
int main() {
    cout << hullVolume6(readPoints()) << "\n";
}
