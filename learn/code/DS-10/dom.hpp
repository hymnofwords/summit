#pragma once
#include <algorithm>
#include <vector>
#include "distinct.hpp"   // for Fenwick

// [region sweep]
struct Point { int x, y; };

// For each corner (X, Y): how many points have x <= X and y <= Y?
inline std::vector<long long> countCorners(std::vector<Point> points, const std::vector<Point>& corners) {
    std::vector<int> ys;
    for (const Point& p : points) ys.push_back(p.y);
    std::sort(ys.begin(), ys.end());
    auto upTo = [&](int y) {              // number of listed y values <= y
        return static_cast<int>(std::upper_bound(ys.begin(), ys.end(), y) - ys.begin());
    };

    std::sort(points.begin(), points.end(), [](const Point& a, const Point& b) { return a.x < b.x; });
    std::vector<int> order(corners.size());
    for (std::size_t i = 0; i < order.size(); ++i) order[i] = static_cast<int>(i);
    std::sort(order.begin(), order.end(), [&](int a, int b) { return corners[a].x < corners[b].x; });

    Fenwick seen(static_cast<int>(ys.size()));
    std::vector<long long> answer(corners.size());
    std::size_t next = 0;
    for (int id : order) {
        while (next < points.size() && points[next].x <= corners[id].x) {
            seen.add(upTo(points[next].y) - 1, 1);   // equal y values share a slot
            ++next;
        }
        answer[id] = seen.prefix(upTo(corners[id].y));
    }
    return answer;
}
// [endregion]
