#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    printf("%d %d\n", 1 + (int)(rng() % 3000), 1 + (int)(rng() % 3000));
}
