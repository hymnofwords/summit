// Prints the table for SRC-03.02 by calling lower_bound and upper_bound on a small array.
#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    std::vector<int> a = {1, 3, 3, 3, 5, 8};
    std::cout << "| x | lower_bound (first ≥ x) | upper_bound (first > x) | upper − lower (copies of x) | Where x would be inserted |\n|---:|---:|---:|---:|---|\n";
    for (int x : {0, 3, 4, 8, 9}) {
        int lo = (int)(std::lower_bound(a.begin(), a.end(), x) - a.begin());
        int up = (int)(std::upper_bound(a.begin(), a.end(), x) - a.begin());
        std::cout << "| " << x << " | " << lo << (lo == (int)a.size() ? " (= n, none)" : "") << " | " << up
                  << (up == (int)a.size() ? " (= n, none)" : "") << " | " << up - lo << " | ";
        if (lo == 0) std::cout << "before " << a[0];
        else if (lo == (int)a.size()) std::cout << "after " << a.back();
        else std::cout << "between " << a[lo - 1] << " and " << a[lo];
        std::cout << " |\n";
    }
}
