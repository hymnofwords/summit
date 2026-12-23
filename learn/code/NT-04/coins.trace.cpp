#include <cstdio>
int main() {
    printf("One solution of 25x + 18y = 839 is x = -4195, y = 5873. All others are x = -4195 + 18t, y = 5873 - 25t.\n\n| t | x | y | 25x + 18y | both >= 0? |\n|:---:|:---:|:---:|:---:|:---:|\n");
    for (long long t = 232; t <= 236; ++t) {
        long long x = -4195 + 18 * t, y = 5873 - 25 * t;
        printf("| %lld | %lld | %lld | %lld | %s |\n", t, x, y, 25 * x + 18 * y, x >= 0 && y >= 0 ? "yes" : "no");
    }
}
