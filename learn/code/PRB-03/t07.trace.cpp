#include <cstdio>
#include <string>
#include <vector>
int main() {
    const int p = 17, m = 6;
    std::printf("| Key x | (3x + 4) mod 17 | slot = that mod 6 |\n|---:|---:|---:|\n");
    std::vector<std::string> chain(m);
    for (int x : {0, 2, 5, 8, 11, 14}) {
        int mid = (3 * x + 4) % p;
        chain[mid % m] += std::to_string(x) + " ";
        std::printf("| %d | %d | %d |\n", x, mid, mid % m);
    }
    std::printf("\n| Slot | Chain |\n|---:|---|\n");
    for (int s = 0; s < m; ++s) std::printf("| %d | %s |\n", s, chain[s].empty() ? "(empty)" : chain[s].c_str());
    // every function of the family against every pair of distinct keys
    int worst = 0, best = 1000, total = p * (p - 1);
    for (int x = 0; x < p; ++x)
        for (int y = x + 1; y < p; ++y) {
            int hit = 0;
            for (int a = 1; a < p; ++a)
                for (int b = 0; b < p; ++b) hit += (a * x + b) % p % m == (a * y + b) % p % m;
            if (hit > worst) worst = hit;
            if (hit < best) best = hit;
        }
    std::printf("\nOver all %d functions, each of the %d key pairs collides under at least %d and at most %d of them. The promise allows %d/6 = %.0f.\n",
                total, p * (p - 1) / 2, best, worst, total, total / 6.0);
}
