#include <bits/stdc++.h>
using namespace std;
// A dial with 10 positions: the turns, what t % m gives, the fixed remainder, and the new position.
int main() {
    long long m = 10, pos = 0;
    long long turns[] = {7, -3, 15, -26, 10, -4};
    printf("| turn t | t %% 10 in C++ | fixed to 0..9 | position before | position after |\n|---:|---:|---:|---:|---:|\n");
    for (long long t : turns) {
        long long raw = t % m, fixed = (t % m + m) % m, before = pos;
        pos = (pos + fixed) % m;
        printf("| %lld | %lld | %lld | %lld | %lld |\n", t, raw, fixed, before, pos);
    }
}
