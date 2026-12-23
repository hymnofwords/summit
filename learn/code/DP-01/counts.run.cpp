#include <bits/stdc++.h>
using namespace std;
// How many binary strings of length n have no three equal bits in a row?
int main() {
    printf("| length n | all strings 2^n | valid strings | share that is valid |\n|---:|---:|---:|---:|\n");
    for (int n : {5, 10, 20, 30, 40, 50, 60}) {
        unsigned long long one = 1, two = 0;
        for (int length = 2; length <= n; ++length) { unsigned long long a = one + two, b = one; one = a; two = b; }
        unsigned long long valid = 2 * (one + two), all = 1ULL << n;
        printf("| %d | %llu | %llu | %.6f |\n", n, all, valid, (double)valid / (double)all);
    }
}
