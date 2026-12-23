#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 11);
    for (int i = 0; i < 4; ++i) putchar('0' + rng() % 2);
    puts("");
}
