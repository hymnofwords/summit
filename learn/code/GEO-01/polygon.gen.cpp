#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    // a star-shaped polygon: points sorted by angle around a point that is not a lattice point
    while (true) {
        int want = R(3, 8);
        vector<pair<double, pair<int, int>>> pts;
        for (int i = 0; i < want; ++i) {
            int x = R(-5, 5), y = R(-5, 5);
            pts.push_back({atan2(y - 0.137, x - 0.291), {x, y}});
        }
        sort(pts.begin(), pts.end());
        bool ok = true;
        double pi = acos(-1.0);
        for (size_t i = 0; i < pts.size(); ++i) {
            double gap = pts[(i + 1) % pts.size()].first - pts[i].first;
            if (gap <= 0) gap += 2 * pi;
            if (gap < 1e-9 || gap >= pi) ok = false;
        }
        if (!ok) continue;
        bool cw = R(0, 1);
        if (cw) reverse(pts.begin(), pts.end());
        cout << pts.size() << "\n";
        for (auto& [ang, q] : pts) cout << q.first << " " << q.second << "\n";
        break;
    }
    cout << R(-5, 5) << " " << R(-5, 5) << "\n";
}
