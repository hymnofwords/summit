#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Keep S = sum of count x count x value while the window grows and shrinks over 3 1 3 3.\n\n| step | value | count before | change to S | S |\n|:---|:---:|:---:|:---:|:---:|\n");
    int cnt[4] = {0}; long long s = 0;
    auto add = [&](int v) { long long d = (2 * cnt[v] + 1) * v; int c = cnt[v]++; s += d; printf("| add | %d | %d | +%lld | %lld |\n", v, c, d, s); };
    auto rem = [&](int v) { int c = cnt[v]--; long long d = (2 * cnt[v] + 1) * v; s -= d; printf("| remove | %d | %d | -%lld | %lld |\n", v, c, d, s); };
    add(3); add(1); add(3); add(3); rem(3); rem(1);
}
