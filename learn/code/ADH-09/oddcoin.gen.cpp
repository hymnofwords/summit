#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 29);
    int n = 3 + rng() % (rng() % 10 == 0 ? 37 : 11);
    printf("%d %d %c\n", n, 1 + (int)(rng() % n), rng() % 2 ? 'H' : 'L');
}
