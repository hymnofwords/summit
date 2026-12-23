#include <bits/stdc++.h>
using namespace std;
// The most questions each strategy needs, over every possible secret, against the number of questions the information bound allows.
int bound(long long n, int k) { int q = 0; __int128 reach = 1; while (reach < n) { reach *= k; ++q; } return q; }
int main() {
    printf("| places / coins n | top of the hill: worst case measured | spoiled jars: worst case measured | light coin: worst case measured | bound for 2 replies: ceil(log2 n) | bound for the jars: ceil(log2 (n + 1)) | bound for 3 replies: ceil(log3 n) |\n|---:|---:|---:|---:|---:|---:|---:|\n");
    for (int n : {1, 2, 3, 5, 8, 9, 10, 27, 100, 1000, 5000}) {
        int worstPeak = 0, worstJar = 0, worstCoin = 0;
        for (int p = 1; p <= n; ++p) {
            int asked = 0, lo = 1, hi = n;
            while (lo < hi) { int mid = (lo + hi) / 2; ++asked; if (mid < p) lo = mid + 1; else hi = mid; }
            worstPeak = max(worstPeak, asked);
        }
        for (int p = 1; p <= n + 1; ++p) {
            int asked = 0, lo = 1, hi = n + 1;
            while (lo < hi) { int mid = (lo + hi) / 2; ++asked; if (mid >= p) hi = mid; else lo = mid + 1; }
            worstJar = max(worstJar, asked);
        }
        for (int light = 1; light <= n; ++light) {
            int asked = 0, lo = 1, hi = n;
            while (lo < hi) {
                int m = (hi - lo + 3) / 3;
                ++asked;
                if (light < lo + m) hi = lo + m - 1;
                else if (light < lo + 2 * m) { lo += m; hi = lo + m - 1; }
                else lo += 2 * m;
            }
            worstCoin = max(worstCoin, asked);
        }
        printf("| %d | %d | %d | %d | %d | %d | %d |\n", n, worstPeak, worstJar, worstCoin, bound(n, 2), bound(n + 1, 2), bound(n, 3));
    }
    printf("\nEvery measured column equals its bound: the searches use exactly as many questions as the information bound says is unavoidable. The jar search has n + 1 possible answers, so it is compared with ceil(log2 (n + 1)).\n");
}
