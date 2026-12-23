#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 35);
    int alpha = 2 + rng() % 3;
    for (int k = 0; k < 2; ++k) {
        int len = 1 + rng() % 9;
        for (int i = 0; i < len; ++i) putchar('a' + (int)(rng() % alpha));
        putchar('\n');
    }
}
