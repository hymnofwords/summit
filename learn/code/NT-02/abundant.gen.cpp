#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8461 + 13);
    int mode = rng() % 3;
    int top = mode == 0 ? 40 : mode == 1 ? 300 : 2500;
    printf("%d\n", 1 + (int)(rng() % top));
}
