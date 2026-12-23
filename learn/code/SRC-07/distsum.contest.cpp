// Distinct numbers with a given sum, contest version: counting does not need a search at all.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int M, k, S;
    scanf("%d %d %d", &M, &k, &S);
    // [region snippet]
    // ways[j][s] = number of sets of j distinct numbers (among those seen so far) with sum s.
    vector<vector<long long>> ways(k + 1, vector<long long>(S + 1, 0));
    ways[0][0] = 1;
    for (int x = 1; x <= M; ++x)
        for (int j = k; j >= 1; --j)                    // downwards, so number x is used at most once
            for (int s = S; s >= x; --s) ways[j][s] += ways[j - 1][s - x];
    // [endregion]
    printf("%lld\n", ways[k][S]);
}
