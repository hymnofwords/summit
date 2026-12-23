#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000039 + 104);
    int n = 1 + rng() % 12;
    printf("%d %d\n", n, 1 + (int)(rng() % (n + 1)));
}
