#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000073 + 78);
    printf("%d %d\n", 1 + (int)(rng() % 8), 1 + (int)(rng() % 4));
}
