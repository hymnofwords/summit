// Demo only: a "last element <= x" search whose loop can run forever (traced in infinite.trace.md).
#include <iostream>
#include <vector>
int main() {
    int n;
    long long x;
    std::cin >> n >> x;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    // [region bug]
    int lo = 0, hi = n - 1;                // the answer is somewhere in a[lo..hi], both ends included
    while (lo < hi) {
        int mid = (lo + hi) / 2;           // rounds down: when hi = lo + 1, mid is lo itself
        if (a[mid] <= x) lo = mid;         // keeps mid, because mid might be the answer
        else hi = mid - 1;
    }
    // [endregion]
    std::cout << lo << '\n';
}
