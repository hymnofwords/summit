#include <bits/stdc++.h>
using namespace std;
// Calls made by "try everything" for the best pick with no two neighbours, against the table steps.
long long calls = 0;
long long pickAll(const vector<long long>& a, int i) {
    ++calls;
    if (i >= (int)a.size()) return 0;
    return max(pickAll(a, i + 1), a[i] + pickAll(a, i + 2));
}
int main() {
    mt19937_64 rng(1);
    printf("| numbers n | calls of the try-everything recursion | steps of the table | recursion calls per table step |\n|---:|---:|---:|---:|\n");
    for (int n : {10, 20, 25, 30, 35, 40}) {
        vector<long long> a(n);
        for (auto& x : a) x = (long long)(rng() % 100);
        calls = 0;
        long long viaRecursion = pickAll(a, 0);
        vector<long long> best(n + 1, 0);
        for (int i = 1; i <= n; ++i) best[i] = max(best[i - 1], a[i - 1] + (i >= 2 ? best[i - 2] : 0));
        if (viaRecursion != best[n]) { printf("MISMATCH\n"); return 1; }
        printf("| %d | %lld | %d | %.0f |\n", n, calls, n, (double)calls / n);
    }
}
