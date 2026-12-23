#include <bits/stdc++.h>
using namespace std;
// Trading with a rest day after each sale: prices 1 2 3 0 2.
int main() {
    vector<long long> price = {1, 2, 3, 0, 2};
    const long long NEG = -(1LL << 60);
    long long holding = NEG, soldToday = NEG, freeMoney = 0;
    auto show = [](long long v) { return v < -1000000 ? string("-") : to_string(v); };
    printf("States after each day: holding a share / sold today (must rest) / free with nothing.\n\n| day | price | holding | sold today | free |\n|---:|---:|---:|---:|---:|\n| 0 | - | - | - | 0 |\n");
    int day = 0;
    for (long long p : price) {
        long long nh = max(holding, freeMoney - p), ns = holding == NEG ? NEG : holding + p, nf = max(freeMoney, soldToday);
        holding = nh; soldToday = ns; freeMoney = nf;
        printf("| %d | %lld | %s | %s | %s |\n", ++day, p, show(holding).c_str(), show(soldToday).c_str(), show(freeMoney).c_str());
    }
    printf("\nBest profit: max(sold today, free) = %lld (buy at 1, sell at 2, rest, buy at 0, sell at 2).\n", max(soldToday, freeMoney));
}
