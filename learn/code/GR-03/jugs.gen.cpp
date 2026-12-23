#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000051 + 205);
    int A = 1 + rng() % 9, B = 1 + rng() % 9, T = rng() % (max(A, B) + 3);
    printf("%d %d %d\n", A, B, T);
}
