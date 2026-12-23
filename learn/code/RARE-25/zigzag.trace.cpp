// Fixed steps on (x-3)^2 + 4(y-2)^2, starting at (0, 0).
#include <cstdio>
#include <initializer_list>

int main() {
    for (double rate : {0.10, 0.24, 0.26}) {
        std::printf("#### Step size %.2f\n\n| k | x | y | f |\n|---|---|---|---|\n", rate);
        double x = 0, y = 0;
        for (int k = 0; k <= 5; ++k) {
            std::printf("| %d | %.3f | %.3f | %.3f |\n", k, x, y, (x - 3) * (x - 3) + 4 * (y - 2) * (y - 2));
            double gx = 2 * (x - 3), gy = 8 * (y - 2);
            x -= rate * gx;
            y -= rate * gy;
        }
        std::printf("\n");
    }
}
