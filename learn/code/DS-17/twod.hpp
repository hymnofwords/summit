#pragma once
#include <algorithm>
#include <utility>
#include <vector>

// [region dense]
// Point add, rectangle sum on an n x m grid. Rows and columns are 0-based outside.
struct Bit2 {
    int n, m;
    std::vector<long long> t;
    Bit2(int rows, int cols) : n(rows), m(cols), t(static_cast<size_t>(rows + 1) * (cols + 1), 0) {}
    void add(int r, int c, long long v) {
        for (int i = r + 1; i <= n; i += i & -i)
            for (int j = c + 1; j <= m; j += j & -j) t[i * (m + 1) + j] += v;
    }
    long long prefix(int r, int c) const {     // rows [0, r), columns [0, c)
        long long s = 0;
        for (int i = r; i > 0; i -= i & -i)
            for (int j = c; j > 0; j -= j & -j) s += t[i * (m + 1) + j];
        return s;
    }
    long long sum(int r1, int c1, int r2, int c2) const {   // inclusive corners
        return prefix(r2 + 1, c2 + 1) - prefix(r1, c2 + 1) - prefix(r2 + 1, c1) + prefix(r1, c1);
    }
};
// [endregion]

// [region offline]
// Same job for huge coordinates, when every point that will ever be added is known first.
struct OfflineBit2 {
    std::vector<long long> xs;                    // sorted distinct x
    std::vector<std::vector<long long>> ys, t;    // per outer node: sorted y, inner Fenwick
    explicit OfflineBit2(const std::vector<std::pair<long long, long long>>& points) {
        for (auto [x, y] : points) xs.push_back(x);
        std::sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
        ys.resize(xs.size() + 1);
        for (auto [x, y] : points)
            for (size_t i = rankX(x) + 1; i <= xs.size(); i += i & -i) ys[i].push_back(y);
        t.resize(ys.size());
        for (size_t i = 1; i < ys.size(); ++i) {
            std::sort(ys[i].begin(), ys[i].end());
            ys[i].erase(std::unique(ys[i].begin(), ys[i].end()), ys[i].end());
            t[i].assign(ys[i].size() + 1, 0);
        }
    }
    size_t rankX(long long x) const { return std::lower_bound(xs.begin(), xs.end(), x) - xs.begin(); }
    void add(long long x, long long y, long long v) {          // (x, y) must be a known point
        for (size_t i = rankX(x) + 1; i <= xs.size(); i += i & -i)
            for (size_t j = std::lower_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin() + 1; j < t[i].size(); j += j & -j)
                t[i][j] += v;
    }
    long long below(long long x, long long y) const {          // points with px <= x and py <= y
        long long s = 0;
        size_t i = std::upper_bound(xs.begin(), xs.end(), x) - xs.begin();
        for (; i > 0; i -= i & -i)
            for (size_t j = std::upper_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin(); j > 0; j -= j & -j)
                s += t[i][j];
        return s;
    }
    long long sum(long long x1, long long y1, long long x2, long long y2) const {
        return below(x2, y2) - below(x1 - 1, y2) - below(x2, y1 - 1) + below(x1 - 1, y1 - 1);
    }
};
// [endregion]

// [region rect]
// Rectangle add, rectangle sum: four grids of difference-array terms.
struct RectBit2 {
    int n, m;
    Bit2 a, b, c, d;
    RectBit2(int rows, int cols) : n(rows), m(cols), a(rows, cols), b(rows, cols), c(rows, cols), d(rows, cols) {}
    void corner(int r, int col, long long v) {   // add v to every cell with row >= r, column >= col
        if (r >= n || col >= m) return;
        a.add(r, col, v);
        b.add(r, col, v * r);
        c.add(r, col, v * col);
        d.add(r, col, v * r * col);
    }
    void add(int r1, int c1, int r2, int c2, long long v) {
        corner(r1, c1, v);
        corner(r2 + 1, c1, -v);
        corner(r1, c2 + 1, -v);
        corner(r2 + 1, c2 + 1, v);
    }
    long long prefix(int r, int col) const {     // rows [0, r), columns [0, col)
        return a.prefix(r, col) * r * col - b.prefix(r, col) * col - c.prefix(r, col) * r + d.prefix(r, col);
    }
    long long sum(int r1, int c1, int r2, int c2) const {
        return prefix(r2 + 1, c2 + 1) - prefix(r1, c2 + 1) - prefix(r2 + 1, c1) + prefix(r1, c1);
    }
};
// [endregion]
