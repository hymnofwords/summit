#pragma once
#include <algorithm>
#include <iostream>
#include <vector>

// [region types]
struct Point {
    long long x = 0, y = 0;
};

// A straight-line drawing: vertex i sits at at[i], and no two edges cross.
struct Drawing {
    std::vector<Point> at;
    std::vector<std::pair<int, int>> edges;  // no loops, no repeated edges
};
// [endregion]

inline Drawing read_drawing() {
    int n = 0, m = 0;
    std::cin >> n >> m;
    Drawing d;
    d.at.resize(n);
    d.edges.resize(m);
    for (Point& p : d.at) std::cin >> p.x >> p.y;
    for (auto& [u, v] : d.edges) {
        std::cin >> u >> v;
        --u, --v;
    }
    return d;
}

// [region angle]
// Is the direction a before the direction b, turning anticlockwise from the positive x axis?
inline bool turns_before(Point a, Point b) {
    bool lower_a = a.y < 0 || (a.y == 0 && a.x < 0);
    bool lower_b = b.y < 0 || (b.y == 0 && b.x < 0);
    if (lower_a != lower_b) return lower_b;  // the upper half comes first
    return a.x * b.y - a.y * b.x > 0;        // exact: no atan2, no rounding
}
// [endregion]

// Edge i gives two darts: 2i runs u -> v and 2i + 1 runs v -> u.
struct Faces {
    std::vector<int> face_of;                  // dart -> face number
    std::vector<std::vector<int>> walk;        // face -> its darts in order
    std::vector<long long> twice_area;         // positive: bounded face; otherwise: outside

    // [region rotation]
    static std::vector<int> next_darts(const Drawing& d) {
        int n = int(d.at.size()), darts = 2 * int(d.edges.size());
        auto head = [&](int h) { return h % 2 == 0 ? d.edges[h / 2].second : d.edges[h / 2].first; };
        std::vector<std::vector<int>> out(n);  // darts leaving each vertex
        for (int h = 0; h < darts; ++h) out[head(h ^ 1)].push_back(h);
        std::vector<int> place(darts);
        for (int v = 0; v < n; ++v) {
            auto towards = [&](int h) {
                return Point{d.at[head(h)].x - d.at[v].x, d.at[head(h)].y - d.at[v].y};
            };
            std::sort(out[v].begin(), out[v].end(),
                      [&](int a, int b) { return turns_before(towards(a), towards(b)); });
            for (int i = 0; i < int(out[v].size()); ++i) place[out[v][i]] = i;
        }
        std::vector<int> next(darts);
        for (int h = 0; h < darts; ++h) {
            int v = head(h), back = h ^ 1, degree = int(out[v].size());
            next[h] = out[v][(place[back] + degree - 1) % degree];  // first turn clockwise from "back"
        }
        return next;
    }
    // [endregion]

    // [region walk]
    explicit Faces(const Drawing& d) {
        std::vector<int> next = next_darts(d);
        int darts = int(next.size());
        face_of.assign(darts, -1);
        auto tail = [&](int h) { return h % 2 == 0 ? d.edges[h / 2].first : d.edges[h / 2].second; };
        for (int start = 0; start < darts; ++start) {
            if (face_of[start] >= 0) continue;
            int id = int(walk.size());
            walk.push_back({});
            __int128 sum = 0;
            Point origin = d.at[tail(start)];
            for (int h = start; face_of[h] < 0; h = next[h]) {
                face_of[h] = id;
                walk[id].push_back(h);
                Point a = d.at[tail(h)], b = d.at[tail(h ^ 1)];
                sum += (a.x - origin.x) * (b.y - origin.y) - (a.y - origin.y) * (b.x - origin.x);
            }
            twice_area.push_back((long long)sum);
        }
    }
    // [endregion]
};
