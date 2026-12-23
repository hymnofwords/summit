#include <cstdio>
#include "series.hpp"
static void show(const char* name, const std::vector<long long>& dp) {
    std::printf("| %s |", name);
    for (long long v : dp) std::printf(" %lld |", v);
    std::printf("\n");
}
int main() {
    std::vector<long long> dp(9, 0);
    dp[0] = 1;
    std::printf("| Coefficient of x^s, s = |");
    for (int s = 0; s <= 8; ++s) std::printf(" %d |", s);
    std::printf("\n|---|");
    for (int s = 0; s <= 8; ++s) std::printf("---:|");
    std::printf("\n");
    show("start: 1", dp);
    add_kind(dp, 1, 2);
    show("after weight 1, up to 2 copies", dp);
    add_kind(dp, 2, 2);
    show("after weight 2, up to 2 copies", dp);
    add_kind(dp, 3, 1);
    show("after weight 3, up to 1 copy", dp);
    remove_kind(dp, 2, 2);
    show("weight 2 divided out again", dp);
}
