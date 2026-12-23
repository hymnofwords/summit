#include <bits/stdc++.h>
using namespace std;
typedef __int128 big;

// Exact number of steps. The caller keeps n small enough that nothing overflows a 128-bit integer.
big stepsOf(const string& shape, long long n) {
    if (shape == "n") return n;
    if (shape == "nlogn") {
        int bits = 0;                                    // number of binary digits of n = floor(log2 n) + 1
        for (long long t = n; t > 0; t >>= 1) ++bits;
        return (big)n * bits;
    }
    if (shape == "n2") return (big)n * n;
    if (shape == "n3") return (big)n * n * n;
    big result = 1;
    if (shape == "2^n") { for (long long i = 0; i < n; ++i) result *= 2; return result; }
    for (long long i = 2; i <= n; ++i) result *= i;      // "n!"
    return result;
}

// Beyond this n the steps are certainly above 10^18, so there is no point searching further.
long long searchLimit(const string& shape) {
    if (shape == "n" || shape == "nlogn") return 1000000000000000000LL;
    if (shape == "n2") return 1000000001LL;
    if (shape == "n3") return 1000001LL;
    if (shape == "2^n") return 62;
    return 21;
}

// The steps grow with n, so binary search finds the last n that still fits.
long long largestN(const string& shape, long long budget) {
    long long lo = 0, hi = searchLimit(shape);           // n = 0 stands for "nothing fits"
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (stepsOf(shape, mid) <= budget) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

int main() {
    int q;
    cin >> q;
    while (q--) {
        string shape;
        long long budget;
        cin >> shape >> budget;
        cout << largestN(shape, budget) << "\n";
    }
}
