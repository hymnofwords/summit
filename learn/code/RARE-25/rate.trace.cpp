// Fixed-length-rule walking on the same three houses: the error against the promised bound.
#include <algorithm>
#include <cmath>
#include <cstdio>

const double hx[3] = {0, 8, 1}, hy[3] = {0, 0, 6};

double cost(double x, double y) {
    double s = 0;
    for (int i = 0; i < 3; ++i) s += std::hypot(x - hx[i], y - hy[i]);
    return s;
}

int main() {
    // The reference value: a very long search over a fine shrinking grid.
    double bx = 3, by = 2;
    for (double s = 4; s > 1e-10; s *= 0.5)
        for (int moved = 1; moved;) {
            moved = 0;
            for (int i = -2; i <= 2; ++i)
                for (int j = -2; j <= 2; ++j)
                    if (cost(bx + i * s, by + j * s) < cost(bx, by) - 1e-15) bx += i * s, by += j * s, moved = 1;
        }
    double best = cost(bx, by), R = std::hypot(3 - bx, 2 - by), L = 3;
    std::printf("| Steps T | Cost at the average point | Error | Promise RL / sqrt(T) |\n|---|---|---|---|\n");
    for (int T : {10, 100, 1000, 10000}) {
        double x = 3, y = 2, sx = 0, sy = 0, eta = R / (L * std::sqrt(double(T)));
        for (int t = 0; t < T; ++t) {
            sx += x;
            sy += y;
            double gx = 0, gy = 0;
            for (int i = 0; i < 3; ++i) {
                double d = std::hypot(x - hx[i], y - hy[i]);
                if (d > 0) gx += (x - hx[i]) / d, gy += (y - hy[i]) / d;
            }
            x -= eta * gx;
            y -= eta * gy;
        }
        double value = cost(sx / T, sy / T);
        std::printf("| %d | %.8f | %.8f | %.5f |\n", T, value, value - best, R * L / std::sqrt(double(T)));
    }
    std::printf("\nBest point (%.6f, %.6f), best cost %.8f, R = %.5f, L = 3.\n", bx, by, best, R);
}
