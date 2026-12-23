// Trading with a rest day, teaching version.
// Input: n, then the share prices p_1 .. p_n of n days. Each day you may buy one share (if you hold none), sell the
// share you hold, or do nothing. After a sale you must rest the next day (no buying). You start with no share and
// no money. Output the largest total profit.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
long long bestProfit(const vector<long long>& price) {
    const long long NEG = -(1LL << 60);
    // after each day, the best money we can have in each situation:
    long long holding = NEG;      // we own a share
    long long soldToday = NEG;     // we sold today, so tomorrow is a forced rest
    long long free = 0;           // we own nothing and may buy tomorrow
    for (long long p : price) {
        long long nextHolding = max(holding, free - p);      // keep the share, or buy it today with free money
        long long nextSoldToday = holding == NEG ? NEG : holding + p;   // sell the share today
        long long nextFree = max(free, soldToday);            // do nothing; a sale yesterday has now been rested off
        holding = nextHolding;
        soldToday = nextSoldToday;
        free = nextFree;
    }
    return max(soldToday, free);
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> price(n);
    for (auto& p : price) cin >> p;
    cout << bestProfit(price) << "\n";
}
