// SRC-01.01: turn a problem around and test every candidate. A 24-hour digital clock shows HH:MM.
#include <bits/stdc++.h>
using namespace std;

// [region segments]
// Lit segments per digit on a seven-segment display.
const int SEGMENTS[10] = {6, 2, 5, 5, 4, 5, 6, 3, 7, 6};

int litSegments(int hour, int minute) {
    return SEGMENTS[hour / 10] + SEGMENTS[hour % 10] + SEGMENTS[minute / 10] + SEGMENTS[minute % 10];
}
// [endregion]

// [region earliest]
// The earliest time of the day that lights exactly `target` segments, or "none".
// Going from a time to its segments is easy. Going back is hard. So try all 24 * 60 = 1440 times.
string earliestTime(int target) {
    for (int hour = 0; hour < 24; ++hour)
        for (int minute = 0; minute < 60; ++minute)
            if (litSegments(hour, minute) == target) {
                char buffer[8];
                snprintf(buffer, sizeof buffer, "%02d:%02d", hour, minute);
                return buffer;
            }
    return "none";
}
// [endregion]

int main() {
    cout << "| lit segments | earliest time | how many times of the day |\n|---:|:---:|---:|\n";
    for (int target : {8, 10, 14, 18, 20, 24, 28, 30}) {
        int count = 0;
        for (int h = 0; h < 24; ++h)
            for (int m = 0; m < 60; ++m)
                if (litSegments(h, m) == target) ++count;
        cout << "| " << target << " | " << earliestTime(target) << " | " << count << " |\n";
    }
    assert(litSegments(8, 8) == 6 + 7 + 6 + 7);
    assert(earliestTime(100) == "none");
    int total = 0;
    for (int h = 0; h < 24; ++h) for (int m = 0; m < 60; ++m) ++total;
    cout << "\ncandidates tried in the worst case: " << total << "\n";
}
