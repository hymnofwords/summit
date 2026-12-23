#include <bits/stdc++.h>
using namespace std;
// Sums of products over j-element subsets (e1, e2, e3) of [2, 3, 5], modulo 7, one number at a time.
int main() {
    const int p = 7;
    vector<int> a = {2, 3, 5};
    vector<int> e = {1, 0, 0, 0};
    printf("| after number | e1 | e2 | e3 |\n|---|---:|---:|---:|\n| (start) | 0 | 0 | 0 |\n");
    for (int x : a) {
        for (int j = 3; j >= 1; --j) e[j] = (e[j] + x * e[j - 1]) % p;
        printf("| %d | %d | %d | %d |\n", x, e[1], e[2], e[3]);
    }
    printf("\nexact: e1 = 10, e2 = 6 + 10 + 15 = 31, e3 = 30; modulo 7 that is 3, 3, 2\n");
}
