// "Which chapter is page p in?" Input: n chapter lengths (pages), then q page numbers (1-based).
// Output: the chapter number (1-based) holding each page.
#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    // [region ends]
    std::vector<long long> lastPage(n);       // lastPage[i] = number of the last page of chapter i + 1
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long length;
        std::cin >> length;
        total += length;
        lastPage[i] = total;                  // running total: increasing, so it is sorted
    }
    // [endregion]
    int q;
    std::cin >> q;
    for (int k = 0; k < q; k++) {
        long long p;
        std::cin >> p;
        // [region find]
        // The chapter holding page p is the first chapter whose last page is >= p.
        int i = (int)(std::lower_bound(lastPage.begin(), lastPage.end(), p) - lastPage.begin());
        std::cout << i + 1 << '\n';
        // [endregion]
    }
    return 0;
}
