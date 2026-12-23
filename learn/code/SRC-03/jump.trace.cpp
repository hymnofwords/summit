// Prints the jump trace for SRC-03.03: last index with a[i] <= 20.
#include <iostream>
#include <vector>
int main() {
    std::vector<int> a = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
    int n = (int)a.size(), x = 20, k = -1;
    std::cout << "| Jump length b | Try to land on k + b | a[k + b] | Allowed (≤ " << x << ")? | k afterwards |\n|---:|---:|---:|---|---:|\n";
    for (int b = n; b >= 1; b /= 2) {
        while (true) {
            int land = k + b;
            if (land >= n) { std::cout << "| " << b << " | " << land << " | — | no: past the end | " << k << " |\n"; break; }
            bool ok = a[land] <= x;
            if (ok) k = land;
            std::cout << "| " << b << " | " << land << " | " << a[land] << " | " << (ok ? "yes" : "no") << " | " << k << " |\n";
            if (!ok) break;
        }
    }
    std::cout << "\nResult: k = " << k << ", where a[" << k << "] = " << a[k] << " is the last element ≤ " << x << ".\n";
}
