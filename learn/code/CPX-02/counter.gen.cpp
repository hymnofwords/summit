#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    printf("%d\n", (int)(rng() % (rng() % 2 ? 50 : 100000)));
}
