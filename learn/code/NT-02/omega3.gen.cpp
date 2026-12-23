#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3191 + 7);
    int mode = rng() % 3;
    int top = mode == 0 ? 60 : mode == 1 ? 300 : 3000;
    printf("%d\n", 2 + (int)(rng() % (top - 1)));
}
