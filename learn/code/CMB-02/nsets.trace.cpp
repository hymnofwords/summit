#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Numbers 1..100 divisible by none of 2, 3, 5, 7: one term per subset.\n\n| subset | lcm | 100 / lcm | sign | running total |\n|:---|:---:|:---:|:---:|:---:|\n");
    int d[4] = {2, 3, 5, 7}; long long total = 0;
    vector<int> order(16); iota(order.begin(), order.end(), 0);
    stable_sort(order.begin(), order.end(), [](int a, int b) { return __builtin_popcount(a) < __builtin_popcount(b); });
    for (int s : order) {
        long long l = 1; string name;
        for (int i = 0; i < 4; ++i) if (s >> i & 1) { l = lcm(l, (long long)d[i]); name += (name.empty() ? "" : ", ") + to_string(d[i]); }
        int sign = __builtin_popcount(s) % 2 ? -1 : 1;
        total += sign * (100 / l);
        printf("| {%s} | %lld | %lld | %s | %lld |\n", name.c_str(), l, 100 / l, sign > 0 ? "+" : "-", total);
    }
    printf("\n%lld numbers are divisible by none of them.\n", total);
}
