// The coupon till of ADH-02.02: three rules, and what happens when their order changes.
#include <bits/stdc++.h>
using namespace std;

// [region rules]
// Each rule is a small function from an amount in cents to an amount in cents.
long long tenPercentOff(long long cents) {          // rule A: 10% off, rounded down
    return cents - cents / 10;
}
long long fiveOff(long long cents) {                // rule B: 5.00 coupon, never below zero
    return max(0LL, cents - 500);
}
long long freeDelivery(long long cents) {           // rule C: delivery costs 3.00 unless the total is 50.00 or more
    return cents >= 5000 ? cents : cents + 300;
}
// [endregion]

// [region pipeline]
// Applying the rules in the order the statement lists them.
long long till(long long basket, const vector<int>& order) {
    long long cents = basket;
    for (int rule : order) {
        if (rule == 0) cents = tenPercentOff(cents);
        else if (rule == 1) cents = fiveOff(cents);
        else cents = freeDelivery(cents);
    }
    return cents;
}
// [endregion]

int main() {
    const char* names[3] = {"10% off", "5.00 coupon", "delivery"};
    cout << "| order | basket 4000 | basket 5200 | basket 5400 |\n|---|---:|---:|---:|\n";
    vector<int> order = {0, 1, 2};
    do {
        cout << "| " << names[order[0]] << ", " << names[order[1]] << ", " << names[order[2]] << " |";
        for (long long basket : {4000LL, 5200LL, 5400LL}) cout << " " << till(basket, order) << " |";
        cout << "\n";
    } while (next_permutation(order.begin(), order.end()));
}
