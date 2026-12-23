#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> original(n), claimed(n);
    for (auto& x : original) scanf("%lld", &x);
    for (auto& x : claimed) scanf("%lld", &x);
    for (int i = 1; i < n; ++i) {
        if (claimed[i] < claimed[i - 1]) {
            printf("NOT SORTED %d\n", i + 1);
            return 0;
        }
    }
    sort(original.begin(), original.end());
    puts(original == claimed ? "OK" : "DIFFERENT NUMBERS");
}
