#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// How many times is the check called? Binary search on integer ranges, and on a real range with a fixed number of rounds.
int main() {
    printf("| numbers to choose from | one by one (worst case) | binary search |\n|---:|---:|---:|\n");
    for (ll width : {1000LL, 1000000LL, 1000000000LL, 1000000000000LL, 1000000000000000000LL}) {
        ll cut = width;                                   // the answer is the last number: worst case for a scan
        ll lo = 0, hi = width + 1;
        int calls = 0;
        while (hi - lo > 1) { ll mid = lo + (hi - lo) / 2; ++calls; (mid >= cut ? hi : lo) = mid; }
        printf("| %lld | %lld | %d |\n", width, width, calls);
    }
    printf("\n| real range width | wanted accuracy | rounds needed (width / 2^rounds <= accuracy) |\n|---:|---:|---:|\n");
    struct Row { double width, acc; };
    for (Row r : {Row{1e3, 1e-3}, Row{1e6, 1e-6}, Row{1e9, 1e-6}, Row{1e9, 1e-9}}) {
        int rounds = 0;
        double w = r.width;
        while (w > r.acc) { w /= 2; ++rounds; }
        printf("| %g | %g | %d |\n", r.width, r.acc, rounds);
    }
}
