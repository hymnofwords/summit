#include <cstdio>
#include <vector>
using namespace std;
int main() {
    int n = 16;
    vector<int> spf(n + 1, 0), pr;
    printf("Linear sieve up to 16.\n\n| i | smallest prime of i | numbers written at this step |\n|:---:|:---:|:---|\n");
    for (int i = 2; i <= n; ++i) {
        if (!spf[i]) spf[i] = i, pr.push_back(i);
        printf("| %d | %d |", i, spf[i]);
        bool any = false;
        for (int p : pr) {
            if (p > spf[i] || p * i > n) break;
            spf[p * i] = p; any = true;
            printf(" %d = %d x %d", p * i, p, i);
        }
        printf("%s |\n", any ? "" : " none");
    }
}
