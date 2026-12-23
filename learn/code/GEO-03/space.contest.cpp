#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct V { ll x, y, z; };
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
ll dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V cross(V a, V b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
// six times the signed volume of the tetrahedron abcd: 0 means the four points lie in one plane
ll volume6(V a, V b, V c, V d) { return dot(cross(b - a, c - a), d - a); }
// [endregion]
int main() {
    V p[4];
    for (auto& v : p) cin >> v.x >> v.y >> v.z;
    cout << volume6(p[0], p[1], p[2], p[3]) << "\n";
}
