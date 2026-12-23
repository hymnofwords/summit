#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    printf("%d %d %d %d\n", (int)(rng() % 2000), 1 + (int)(rng() % 30), 1 + (int)(rng() % 30), 1 + (int)(rng() % 30));
}
