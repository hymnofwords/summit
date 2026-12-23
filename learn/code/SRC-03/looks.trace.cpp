// For several sizes n, finds by experiment the largest number of looks (elements compared)
// that the closed-range binary search needs, over every target in the array and every gap
// between targets, and prints it next to floor(log2 n) + 1.
#include <iostream>
#include <vector>
int looksFor(const std::vector<long long>& a, long long target) {
    int lo = 0, hi = (int)a.size() - 1, looks = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        looks++;
        if (a[mid] == target) return looks;
        if (a[mid] < target) lo = mid + 1; else hi = mid - 1;
    }
    return looks;
}
int floorLog2(long long n) { int k = 0; while ((2LL << k) <= n) k++; return k; }
int main() {
    std::cout << "| n | Most looks, measured over every target | ⌊log₂ n⌋ + 1 |\n|---:|---:|---:|\n";
    for (long long n : {1LL, 2LL, 3LL, 7LL, 8LL, 10LL, 100LL, 1000LL, 1000000LL}) {
        std::vector<long long> a(n);
        for (long long i = 0; i < n; i++) a[i] = 2 * i + 1;     // odd numbers, so even targets fall in the gaps
        int most = 0;
        for (long long t = 0; t <= 2 * n; t++) { int l = looksFor(a, t); if (l > most) most = l; }
        std::cout << "| " << n << " | " << most << " | " << floorLog2(n) + 1 << " |\n";
    }
    std::cout << "\nFor n = 1,000,000,000 the formula gives " << floorLog2(1000000000LL) + 1 << " looks (not measured: the array would need 8 GB).\n";
}
