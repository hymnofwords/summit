#include <bits/stdc++.h>
using namespace std;
// Tilings of a 2 x n corridor: the calls made by the plain recursion and by the memoised one, for n = 5.
vector<long long> memo;
int plainCalls = 0;
long long plain(int n, int depth, bool show) {
    ++plainCalls;
    if (show) printf("%*swho(%d)\n", depth * 2, "", n);
    if (n <= 1) return 1;
    return plain(n - 1, depth + 1, show) + 2 * plain(n - 2, depth + 1, show);
}
int memoCalls = 0;
long long withMemo(int n, int depth) {
    if (n <= 1) { printf("%*swho(%d) = 1 (base case)\n", depth * 2, "", n); return 1; }
    if (memo[n] != -1) { printf("%*swho(%d) = %lld (looked up)\n", depth * 2, "", n, memo[n]); return memo[n]; }
    ++memoCalls;
    printf("%*swho(%d) computing\n", depth * 2, "", n);
    long long r = withMemo(n - 1, depth + 1) + 2 * withMemo(n - 2, depth + 1);
    printf("%*swho(%d) = %lld (stored)\n", depth * 2, "", n, r);
    return memo[n] = r;
}
int main() {
    printf("Plain recursion, who(n) = who(n-1) + 2 * who(n-2): every call is listed.\n\n");
    long long a = plain(5, 0, true);
    printf("\nResult %lld after %d calls.\n\nWith a table of remembered answers:\n\n", a, plainCalls);
    memo.assign(6, -1);
    long long b = withMemo(5, 0);
    printf("\nResult %lld; the body ran %d times (once for each of n = 2, 3, 4, 5).\n", b, memoCalls);
}
