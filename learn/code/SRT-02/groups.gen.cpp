#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7927 + 37);
    int n = 1 + rng() % 12, mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        int cls = mode == 0 ? 1 : 1 + (int)(rng() % 3);
        int grade = mode == 2 ? (int)(rng() % 1000000001) : (int)(rng() % 3);
        printf("%d %d r%d\n", cls, grade, i + 1);
    }
}
