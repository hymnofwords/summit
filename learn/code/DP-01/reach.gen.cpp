#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000057 + 71);
    printf("%d\n", 1 + (int)(rng() % (rng() % 4 == 0 ? 5000 : 200)));
}
