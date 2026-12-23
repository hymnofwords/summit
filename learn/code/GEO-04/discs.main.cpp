#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region union]
struct Disc { double x, y, r; };
double unionArea(const vector<Disc>& d) {
    const double full = 2 * acos(-1.0);
    double area = 0;
    int n = (int)d.size();
    for (int i = 0; i < n; ++i) {
        auto [x, y, r] = d[i];
        vector<pair<double, double>> hidden;          // arcs of circle i that lie inside other discs
        bool swallowed = false;
        for (int j = 0; j < n && !swallowed; ++j) {
            if (j == i) continue;
            double dx = d[j].x - x, dy = d[j].y - y, dist = hypot(dx, dy);
            if (dist + r <= d[j].r + 1e-12) {         // i lies inside j; of two equal discs the first one stays
                bool same = dist < 1e-12 && fabs(r - d[j].r) < 1e-12;
                if (!same || j < i) swallowed = true;
            } else if (dist < r + d[j].r && dist + d[j].r > r) {
                double mid = atan2(dy, dx);
                double half = acos(clamp((r * r + dist * dist - d[j].r * d[j].r) / (2 * r * dist), -1.0, 1.0));
                double from = mid - half, to = mid + half;
                if (from < 0) from += full, to += full;
                if (to > full) hidden.push_back({from, full}), hidden.push_back({0, to - full});
                else hidden.push_back({from, to});
            }
        }
        if (swallowed) continue;
        sort(hidden.begin(), hidden.end());
        hidden.push_back({full, full});
        double at = 0;                                // everything before this angle is done
        for (auto [from, to] : hidden) {
            if (from > at)                            // the arc from `at` to `from` is on the outline
                area += r * (r * (from - at) + x * (sin(from) - sin(at)) - y * (cos(from) - cos(at))) / 2;
            at = max(at, to);
        }
    }
    return area;
}
// [endregion]
// [region levels]
// result[k] = area covered by at least k discs
vector<double> coveredAtLeast(const vector<Disc>& d) {
    const double full = 2 * acos(-1.0);
    int n = (int)d.size();
    vector<double> area(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        auto [x, y, r] = d[i];
        int count = 0;                                // other discs over the current piece
        vector<pair<double, int>> ends;
        for (int j = 0; j < n; ++j) {
            if (j == i) continue;
            double dx = d[j].x - x, dy = d[j].y - y, dist = hypot(dx, dy), s = d[j].r;
            if (dist + r <= s + 1e-12) {
                bool same = dist < 1e-12 && fabs(r - s) < 1e-12;
                count += !same || j < i;              // of equal discs only the earlier one counts
            } else if (dist < r + s && dist + s > r) {
                double mid = atan2(dy, dx);
                double half = acos(clamp((r * r + dist * dist - s * s) / (2 * r * dist), -1.0, 1.0));
                double from = mid - half, to = mid + half;
                if (from < 0) from += full, to += full;
                if (to > full) ++count, to -= full;   // the piece at angle 0 is already covered
                ends.push_back({from, 1}), ends.push_back({to, -1});
            }
        }
        sort(ends.begin(), ends.end());
        ends.push_back({full, 0});
        double at = 0;
        for (auto [angle, change] : ends) {
            area[count + 1] += r * (r * (angle - at) + x * (sin(angle) - sin(at)) - y * (cos(angle) - cos(at))) / 2;
            at = angle, count += change;
        }
    }
    return area;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<Disc> d(n);
    for (auto& [x, y, r] : d) cin >> x >> y >> r;
    cout << fixed << setprecision(9) << unionArea(d);
    vector<double> area = coveredAtLeast(d);
    for (int k = 1; k <= n; ++k) cout << " " << area[k];
    cout << "\n";
}
