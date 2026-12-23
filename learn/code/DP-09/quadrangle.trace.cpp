#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int p[4] = {0, 2, 3, 6};
    printf("Prefix sums 0 2 3 6 and w(j,i) = (p[i] - p[j])^2. Each small square must satisfy near + near <= far + short.\n\n| j | i | w(j,i) + w(j+1,i+1) | w(j,i+1) + w(j+1,i) | holds |\n|:---:|:---:|:---:|:---:|:---:|\n");
    auto w = [&](int j, int i) { return (p[i] - p[j]) * (p[i] - p[j]); };
    for (int j = 0; j < 3; ++j) for (int i = j + 1; i < 3; ++i) {
        int l = w(j, i) + w(j + 1, i + 1), r = w(j, i + 1) + w(j + 1, i);
        printf("| %d | %d | %d | %d | %s |\n", j, i, l, r, l <= r ? "yes" : "no");
    }
}
