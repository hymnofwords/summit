#include <bits/stdc++.h>
using namespace std;
// How far does the search by brute force have to walk before it reaches the answer the construction gives directly?
int main() {
    printf("| n | answer | permutations looked at by brute force before reaching it | permutations in total |\n|---:|---|---:|---:|\n");
    long long total = 1;
    for (int n = 2; n <= 10; ++n) {
        total *= n;
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        long long looked = 0;
        do {
            ++looked;
            bool ok = true;
            for (int i = 0; i < n; ++i) if (p[i] == i + 1) ok = false;
            if (ok) break;
        } while (next_permutation(p.begin(), p.end()));
        string s;
        for (int i = 0; i < n; ++i) s += to_string(p[i]) + (i + 1 < n ? " " : "");
        printf("| %d | %s | %lld | %lld |\n", n, s.c_str(), looked, total);
    }
    printf("\nThe answer always sits close to the front of the list because the smallest numbers go first, but the search still looks at more and more permutations as n grows; the construction writes the answer in n steps.\n");
}
