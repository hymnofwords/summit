#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000051 + 69);
    printf("%d %d\n", 1 + (int)(rng() % 16), 1 + (int)(rng() % 6));
}
