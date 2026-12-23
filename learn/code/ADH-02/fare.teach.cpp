#include <bits/stdc++.h>
using namespace std;

// Tram fares: the rules are applied in the order the statement gives them.
const int BASE = 2;                 // every trip costs 2, plus 1 per zone crossed
const int DAILY_CAP = 25;           // the day never costs more than this
const int DISCOUNT_FROM_TRIP = 4;   // the 4th trip and later are half price

bool isPeak(int hour) { return (hour >= 7 && hour <= 9) || (hour >= 16 && hour <= 18); }

int main() {
    int n;
    cin >> n;
    long long total = 0;
    for (int trip = 1; trip <= n; ++trip) {
        int zones, hour;
        cin >> zones >> hour;
        long long price = BASE + zones;                       // rule 1
        if (isPeak(hour)) price = price * 3 / 2;              // rule 2: +50%, rounded down
        if (trip >= DISCOUNT_FROM_TRIP) price /= 2;           // rule 3: half, rounded down, after rule 2
        total += price;
    }
    cout << min<long long>(total, DAILY_CAP) << "\n";         // rule 4: the cap applies to the sum
}
