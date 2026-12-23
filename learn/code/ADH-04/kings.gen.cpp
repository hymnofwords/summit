#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000043 + 85);
    int r = 1 + rng() % 4, c = 1 + rng() % 4;
    printf("%d %d\n", r, c);
}
