#include <bits/stdc++.h>
using namespace std;
// How many circles of 1..n (read from the seat of 1) keep every neighbour within 2, and which one is first?
int main() {
    printf("| n | circles read from 1 | of which every neighbour is within 2 | first in dictionary order |\n|---:|---:|---:|---|\n");
    for (int n = 3; n <= 10; ++n) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        long long all = 0, good = 0;
        string first;
        do {
            ++all;
            bool ok = true;
            for (int i = 0; i < n; ++i) if (abs(p[i] - p[(i + 1) % n]) > 2) ok = false;
            if (ok) {
                ++good;
                if (first.empty()) for (int i = 0; i < n; ++i) first += to_string(p[i]) + (i + 1 < n ? " " : "");
            }
        } while (next_permutation(p.begin() + 1, p.end()));
        printf("| %d | %lld | %lld | %s |\n", n, all, good, first.c_str());
    }
    printf("\nValid circles are rare, yet the first one always has the same shape: climb through the evens, come back through the odds.\n");
}
