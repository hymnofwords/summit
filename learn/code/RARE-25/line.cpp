// E3: the best line y = a*x + b in the squared-error sense, by gradient descent.
// Input: n, then n lines "x y". Output: a b.
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<double> x(n), y(n);
    double mean_x = 0;
    for (int i = 0; i < n; ++i) {
        std::cin >> x[i] >> y[i];
        mean_x += x[i];
    }
    mean_x /= n;
    // [region centred]
    double spread = 0;
    for (double& v : x) {
        v -= mean_x;                    // measure x from its average
        spread += v * v;
    }
    double a = 0, c = 0;                // the line is y = a * (x - mean) + c
    for (int step = 0; step < 50; ++step) {
        double slope_a = 0, slope_c = 0;
        for (int i = 0; i < n; ++i) {
            double error = a * x[i] + c - y[i];
            slope_a += 2 * error * x[i];
            slope_c += 2 * error;
        }
        if (spread > 0) a -= 0.4 * slope_a / spread;   // each direction has its own step size
        c -= 0.4 * slope_c / n;
    }
    double b = c - a * mean_x;          // back to y = a * x + b
    // [endregion]
    std::cout << std::fixed << std::setprecision(9) << a << ' ' << b << '\n';
}
