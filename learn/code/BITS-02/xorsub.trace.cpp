#include <bits/stdc++.h>
using namespace std;
// Subarrays with xor 3 in [1, 2, 3, 0, 3], with a map of the prefix xors seen so far.
int main() {
    vector<int> a = {1, 2, 3, 0, 3};
    int K = 3, prefix = 0, total = 0;
    map<int, int> seen = {{0, 1}};
    printf("| i | a[i] | prefix xor | looking for prefix ^ K | earlier prefixes with that value | running total |\n|---:|---:|---:|---:|---:|---:|\n");
    printf("| 0 | - | 0 | - | - | 0 |\n");
    for (int i = 0; i < 5; ++i) {
        prefix ^= a[i];
        int want = prefix ^ K, add = seen.count(want) ? seen[want] : 0;
        total += add;
        ++seen[prefix];
        printf("| %d | %d | %d | %d | %d | %d |\n", i + 1, a[i], prefix, want, add, total);
    }
}
