// The cheapest meeting point by walking downhill.
// Input: n, then n lines "x y w". Output: the smallest total weighted distance.
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

struct House {
    double x, y, w;
};

// [region pull]
double cost(const std::vector<House>& houses, double x, double y) {
    double total = 0;
    for (const House& h : houses) total += h.w * std::hypot(x - h.x, y - h.y);
    return total;
}

// What the strings do to a ring held at (x, y).
struct Pull {
    double px = 0, py = 0;   // sum of the pulls of the houses somewhere else
    double held = 0;         // total weight of the houses exactly here
};

Pull pull_at(const std::vector<House>& houses, double x, double y) {
    Pull p;
    for (const House& h : houses) {
        double dx = h.x - x, dy = h.y - y;
        double d = std::hypot(dx, dy);
        if (d == 0) {
            p.held += h.w;              // no direction to pull in: never divide by d here
        } else {
            p.px += h.w * dx / d;       // unit vector towards the house, times its weight
            p.py += h.w * dy / d;
        }
    }
    return p;
}
// [endregion]

// [region descent]
double best_total(const std::vector<House>& houses) {
    // A house is the best place when the others cannot drag the ring off it.
    for (const House& h : houses) {
        Pull p = pull_at(houses, h.x, h.y);
        if (std::hypot(p.px, p.py) <= p.held + 1e-12) return cost(houses, h.x, h.y);
    }
    // No house is optimal, so the best point is one where the cost is smooth.
    double x = 0, y = 0, weight = 0;
    for (const House& h : houses) {
        x += h.w * h.x;
        y += h.w * h.y;
        weight += h.w;
    }
    x /= weight;                        // start at the weighted average
    y /= weight;
    double value = cost(houses, x, y);
    double step = 1.0;                  // length of the next move we try

    for (int moves = 0; moves < 100000 && step > 1e-12; ++moves) {
        Pull p = pull_at(houses, x, y);
        double strength = std::hypot(p.px, p.py);
        double slope = strength - p.held;          // drop per unit length, at first
        if (slope <= 1e-12) break;                 // the pulls cancel
        double ux = p.px / strength, uy = p.py / strength;

        // Halve the step until the drop is at least half of what the slope promised.
        while (step > 1e-12 && cost(houses, x + step * ux, y + step * uy) > value - 0.5 * step * slope) step /= 2;
        if (step <= 1e-12) break;

        x += step * ux;
        y += step * uy;
        value = cost(houses, x, y);
        step *= 2;                                 // be bolder next time
    }
    return value;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<House> houses(n);
    for (House& h : houses) std::cin >> h.x >> h.y >> h.w;
    std::cout << std::fixed << std::setprecision(9) << best_total(houses) << '\n';
}
