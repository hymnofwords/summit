#include <bits/stdc++.h>
using namespace std;
int main() {
    string s = "<><";
    vector<long long> d(1, 1);
    printf("The pattern is `< > <`, so n = 4. Entry j counts arrangements whose last value has rank j (0 is smallest).\n\n| length | sign used | counts by rank of last |\n|:---:|:---:|:---|\n| 1 | none | 1 |\n");
    for (int len = 2; len <= 4; ++len) {
        vector<long long> pre(len, 0), next(len, 0);
        for (int j = 0; j + 1 < len; ++j) pre[j + 1] = pre[j] + d[j];
        for (int j = 0; j < len; ++j) next[j] = s[len - 2] == '<' ? pre[j] : pre[len - 1] - pre[j];
        d = next;
        printf("| %d | %c | ", len, s[len - 2]);
        for (long long x : d) printf("%lld ", x);
        printf("|\n");
    }
    printf("\nTotal: %lld arrangements.\n", accumulate(d.begin(), d.end(), 0LL));
}
