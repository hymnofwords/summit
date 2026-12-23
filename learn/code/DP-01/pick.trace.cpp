#include <bits/stdc++.h>
using namespace std;
// best[i] = largest sum using only the first i numbers, no two neighbours. Numbers: 2 7 9 3 1 8.
int main() {
    vector<long long> a = {2, 7, 9, 3, 1, 8};
    int n = (int)a.size();
    vector<long long> best(n + 1, 0);
    printf("numbers: 2 7 9 3 1 8\n\n| i | number i | skip it: best[i-1] | take it: number + best[i-2] | best[i] |\n|---:|---:|---:|---:|---:|\n");
    printf("| 0 | - | - | - | 0 |\n");
    for (int i = 1; i <= n; ++i) {
        long long skip = best[i - 1], take = a[i - 1] + (i >= 2 ? best[i - 2] : 0);
        best[i] = max(skip, take);
        printf("| %d | %lld | %lld | %lld | %lld |\n", i, a[i - 1], skip, take, best[i]);
    }
    printf("\nAnswer best[%d] = %lld. Walk back to see what was taken:", n, best[n]);
    vector<int> taken;
    for (int i = n; i >= 1;) {
        if (i >= 2 && best[i] == best[i - 1]) --i;
        else { taken.push_back(i); i -= 2; }
    }
    reverse(taken.begin(), taken.end());
    for (size_t j = 0; j < taken.size(); ++j) printf("%s number %d (%lld)", j ? "," : "", taken[j], a[taken[j] - 1]);
    printf(".\n");
}
