// Prints the trace for SRC-03.03: the first carton that is still good (date >= today) on a shelf ordered by date.
#include <iostream>
#include <vector>
int main() {
    std::vector<int> date = {3, 5, 8, 9, 12, 14, 15, 19, 22};
    int today = 13, n = (int)date.size();
    std::cout << "| Round | lo (a \"no\") | hi (a \"yes\") | mid | date[mid] | Still good? (date ≥ " << today << ") | Move |\n|---:|---:|---:|---:|---:|---|---|\n";
    int lo = -1, hi = n, round = 0;
    while (hi - lo > 1) {
        int mid = lo + (hi - lo) / 2;
        bool good = date[mid] >= today;
        std::cout << "| " << ++round << " | " << lo << " | " << hi << " | " << mid << " | " << date[mid] << " | " << (good ? "yes" : "no")
                  << " | " << (good ? "hi = " : "lo = ") << mid << " |\n";
        if (good) hi = mid; else lo = mid;
    }
    std::cout << "\nThe markers stop at lo = " << lo << " and hi = " << hi << ", which are neighbours. The first good carton is at index " << hi
              << " (date " << date[hi] << "), and the last expired one is at index " << lo << " (date " << date[lo] << ").\n";
}
