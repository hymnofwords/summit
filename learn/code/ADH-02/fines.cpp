// The library-fine statement of ADH-02.01, turned into code one rule at a time.
#include <bits/stdc++.h>
using namespace std;

// [region fine]
// Rules, in the order the statement gives them:
//  1. late days = days after the due date (never negative)
//  2. the first 3 late days are free
//  3. late days 4 to 10 cost 2 coins each
//  4. late day 11 and after cost 5 coins each
//  5. the fine never exceeds the price of the book
//  6. members pay half, rounded down, after the cap
int fine(int lateDays, int price, bool member) {
    int tierA = min(max(lateDays - 3, 0), 7);   // late days 4..10: at most 7 of them
    int tierB = max(lateDays - 10, 0);          // late days 11 and after
    int owed = 2 * tierA + 5 * tierB;
    owed = min(owed, price);
    if (member) owed /= 2;
    return owed;
}
// [endregion]

int main() {
    const int price = 20;
    cout << "| days late | tier A days | tier B days | before the cap | after the cap | member pays |\n|---:|---:|---:|---:|---:|---:|\n";
    for (int late : {0, 3, 4, 5, 10, 11, 12, 13, 14, 20}) {
        int a = min(max(late - 3, 0), 7), b = max(late - 10, 0);
        int raw = 2 * a + 5 * b;
        cout << "| " << late << " | " << a << " | " << b << " | " << raw << " | " << min(raw, price)
             << " | " << fine(late, price, true) << " |\n";
        assert(fine(late, price, false) == min(raw, price));
    }
    // Statement sample, checked before any other test: price 20, 12 days late, member -> 10.
    assert(fine(12, 20, true) == 10);
    assert(fine(3, 20, false) == 0 && fine(4, 20, false) == 2);
}
