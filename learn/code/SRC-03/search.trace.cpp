// Prints the two trace tables for SRC-03.01 by running the search and logging each round.
#include <iostream>
#include <string>
#include <vector>
void trace(const std::vector<int>& a, int target) {
    std::cout << "Searching for " << target << ":\n\n";
    std::cout << "| Round | lo | hi | mid = lo + (hi − lo) / 2 | a[mid] | Decision |\n|---:|---:|---:|---:|---:|---|\n";
    int lo = 0, hi = (int)a.size() - 1, round = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        round++;
        std::cout << "| " << round << " | " << lo << " | " << hi << " | " << mid << " | " << a[mid] << " | ";
        if (a[mid] == target) { std::cout << a[mid] << " = " << target << ": found at index " << mid << " |\n\n"; return; }
        if (a[mid] < target) { std::cout << a[mid] << " < " << target << ", so the target can only be to the right: lo = " << mid + 1 << " |\n"; lo = mid + 1; }
        else { std::cout << a[mid] << " > " << target << ", so the target can only be to the left: hi = " << mid - 1 << " |\n"; hi = mid - 1; }
    }
    std::cout << "| " << round + 1 << " | " << lo << " | " << hi << " | — | — | lo > hi: the range is empty, so " << target << " is not in the array |\n\n";
}
int main() {
    std::vector<int> a = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    trace(a, 23);
    trace(a, 40);
}
