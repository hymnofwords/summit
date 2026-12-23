// The downhill walk on three houses of weight 1, from the average.
#include <cmath>
#include <cstdio>

const double hx[3] = {0, 8, 1}, hy[3] = {0, 0, 6};

double cost(double x, double y) {
    double s = 0;
    for (int i = 0; i < 3; ++i) s += std::hypot(x - hx[i], y - hy[i]);
    return s;
}

int main() {
    double x = 3, y = 2, step = 1, value = cost(x, y);
    std::printf("| Move | Position | Cost | Pull (x, y) | Pull length | Step taken |\n|---|---|---|---|---|---|\n");
    for (int k = 0; k <= 7; ++k) {
        double px = 0, py = 0;
        for (int i = 0; i < 3; ++i) {
            double d = std::hypot(hx[i] - x, hy[i] - y);
            px += (hx[i] - x) / d;
            py += (hy[i] - y) / d;
        }
        double len = std::hypot(px, py);
        double s = step;
        while (cost(x + s * px / len, y + s * py / len) > value - 0.5 * s * len) s /= 2;
        std::printf("| %d | (%.4f, %.4f) | %.6f | (%.4f, %.4f) | %.4f | %.4f |\n", k, x, y, value, px, py, len, s);
        x += s * px / len;
        y += s * py / len;
        value = cost(x, y);
        step = 2 * s;
    }
}
