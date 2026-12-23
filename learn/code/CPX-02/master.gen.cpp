#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int b = 2 + rng() % 4;
    printf("%d %d %d %d\n", 1 + (int)(rng() % 4), b, (int)(rng() % 3), 1 + (int)(rng() % 3000));
}
