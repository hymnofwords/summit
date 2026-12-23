// Every small failure quoted in the lesson. Each block prints what really happens.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <initializer_list>

// [region compass]
// Try the four compass moves; keep any that helps; then shrink the step.
template <class F>
void compass(F f, double& x, double& y, double step, double shrink, bool diagonals = false) {
    const int dx[8] = {1, -1, 0, 0, 1, 1, -1, -1}, dy[8] = {0, 0, 1, -1, 1, -1, 1, -1};
    for (; step > 1e-12; step *= shrink)
        for (int k = 0; k < (diagonals ? 8 : 4); ++k) {
            double nx = x + step * dx[k], ny = y + step * dy[k];
            if (f(nx, ny) < f(x, y)) x = nx, y = ny;
        }
}
// [endregion]

int main() {
    {
        const double p[5] = {0, 1, 2, 3, 100};
        auto f = [&](double m) { double s = 0; for (double v : p) s += std::fabs(v - m); return s; };
        std::printf("1 average: mean %.1f costs %.1f, median 2 costs %.1f\n", 21.2, f(21.2), f(2));
    }
    {
        auto f = [](double x, double y) { return std::fabs(x + y - 4) + 3 * std::fabs(x - y); };
        std::printf("2 ridge: f(0,0)=%.2f", f(0, 0));
        std::printf("  moves of 0.1: %.2f %.2f %.2f %.2f  diagonal (0.1,0.1): %.2f\n", f(0.1, 0), f(-0.1, 0), f(0, 0.1), f(0, -0.1), f(0.1, 0.1));
        double x = 0, y = 0;
        compass(f, x, y, 1.0, 0.99);
        std::printf("2 ridge: compass ends at (%.3f, %.3f) value %.3f; true minimum 0 at (2,2)\n", x, y, f(x, y));
    }
    {
        const double d = std::sqrt(0.5);
        auto g = [&](double x, double y) {
            // house of weight 1 at the origin, two houses of weight 0.85 far away along the axes
            return std::hypot(x, y) + 0.85 * std::hypot(x - 1000, y) + 0.85 * std::hypot(x, y - 1000);
        };
        std::printf("3 house: pull length %.4f, held 1\n", std::hypot(0.85, 0.85));
        std::printf("3 house: g(0,0)=%.6f east %.6f north %.6f west %.6f south %.6f diagonal %.6f\n",
                    g(0, 0), g(0.1, 0), g(0, 0.1), g(-0.1, 0), g(0, -0.1), g(0.1 * d, 0.1 * d));
        double x = 0, y = 0;
        compass(g, x, y, 1.0, 0.99);
        std::printf("3 house: four moves end at (%.4f, %.4f) value %.6f\n", x, y, g(x, y));
        x = 0, y = 0;
        compass(g, x, y, 1.0, 0.99, true);
        std::printf("3 house: eight moves end at (%.4f, %.4f) value %.6f\n", x, y, g(x, y));
    }
    {
        auto f = [](double x, double y) { return std::hypot(x - 10, y); };
        double x = 0, y = 0;
        compass(f, x, y, 1.0, 0.5);
        std::printf("4 schedule: start (0,0), goal (10,0), step 1 halved each round, ends at (%.3f, %.3f)\n", x, y);
    }
    {
        auto f = [](double x) { return (x - 3) * (x - 3); };
        for (double h : {1e-3, 1e-6, 1e-12, 1e-18})
            std::printf("5 difference: h=%g slope at 1 = %.6f (true -4)\n", h, (f(1 + h) - f(1 - h)) / (2 * h));
    }
    {
        auto f = [](double x) { return std::sqrt(std::fabs(x)) + std::sqrt(std::fabs(x - 4)) + std::sqrt(std::fabs(x - 5)); };
        for (double start : {0.5, 4.5}) {
            double x = start, step = 0.25;
            while (step > 1e-9) {
                if (f(x + step) < f(x)) x += step;
                else if (f(x - step) < f(x)) x -= step;
                else step /= 2;
            }
            std::printf("6 many dips: start %.1f ends at %.4f cost %.4f\n", start, x, f(x));
        }
    }
    {
        double x = 1000, y = 1;
        int k = 0;
        auto f = [](double a, double b) { return 0.0001 * a * a + b * b; };
        for (;; ++k) {
            double nx = x - 0.4 * 0.0002 * x, ny = y - 0.4 * 2 * y;
            if (f(x, y) - f(nx, ny) < 0.01) break;
            x = nx, y = ny;
        }
        std::printf("7 stopping: stopped after %d steps at x=%.1f, value %.3f; minimum is 0\n", k, x, f(x, y));
    }
    {
        double x = 2, y = 3, dx = 2 - x, dy = 3 - y, d = std::hypot(dx, dy);
        std::printf("8 at a house: pull x = %f\n", dx / d);
    }
    {
        // Example 3: one fixed step on raw data, then on centred data.
        const double x[5] = {1000, 1001, 1002, 1003, 1004}, y[5] = {2001, 2004, 2005, 2006, 2009};
        double squares = 0;
        for (double v : x) squares += v * v;
        double a = 0, b = 0, eta = 1 / (2 * (squares + 5));
        for (int k = 1; k <= 1000000; ++k) {
            double ga = 0, gb = 0;
            for (int i = 0; i < 5; ++i) {
                double e = a * x[i] + b - y[i];
                ga += 2 * e * x[i];
                gb += 2 * e;
            }
            a -= eta * ga;
            b -= eta * gb;
        }
        std::printf("9 raw line: after 1000000 steps a=%.3f b=%.3f (true 1.8, 201.4)\n", a, b);
        double c = 0;
        a = 0;
        for (int k = 0; k <= 5; ++k) {
            double ga = 0, gc = 0, f = 0;
            for (int i = 0; i < 5; ++i) {
                double u = x[i] - 1002, e = a * u + c - y[i];
                ga += 2 * e * u;
                gc += 2 * e;
                f += e * e;
            }
            std::printf("9 centred line: %d steps, squared error %.3f\n", k, f);
            a -= 0.4 * ga / 10;
            c -= 0.4 * gc / 5;
        }
    }
    {
        // Example E1: where does the best substation sit as the trench price k grows?
        for (double k : {0.0, 2.0, 3.0, 8.0}) {
            auto f = [&](double px, double py) {
                return std::hypot(px, py - 4) + std::hypot(px - 6, py - 8) + 2 * std::hypot(px - 10, py - 3) + k * std::fabs(py);
            };
            auto lowest_y = [&](double px) {
                double lo = -100, hi = 100;
                for (int r = 0; r < 100; ++r) {
                    double t = (hi - lo) / 3;
                    if (f(px, lo + t) < f(px, hi - t)) hi -= t;
                    else lo += t;
                }
                return lo;
            };
            double lo = -100, hi = 100;
            for (int r = 0; r < 100; ++r) {
                double t = (hi - lo) / 3;
                if (f(lo + t, lowest_y(lo + t)) < f(hi - t, lowest_y(hi - t))) hi -= t;
                else lo += t;
            }
            double y = lowest_y(lo);
            std::printf("10 substation: k=%.0f best (%.3f, %.3f) cost %.3f\n", k, lo, std::fabs(y) < 5e-4 ? 0.0 : y, f(lo, y));
        }
    }
}
