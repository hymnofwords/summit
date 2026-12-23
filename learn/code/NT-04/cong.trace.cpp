#include <cstdio>
int main() {
    printf("Every product 6*x modulo 10, for x = 0..9.\n\n| x | 6x | 6x mod 10 |\n|:---:|:---:|:---:|\n");
    for (int x = 0; x < 10; ++x) printf("| %d | %d | %d |\n", x, 6 * x, 6 * x % 10);
}
