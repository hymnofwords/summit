#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = rng() % 9;
    printf("%d %d\n", n, (int)(rng() % (n + 2)));
}
