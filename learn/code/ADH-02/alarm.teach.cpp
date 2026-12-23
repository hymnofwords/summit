#include <bits/stdc++.h>
using namespace std;

// One pass with a counter for the current streak, a flag for "alarm already fired"
// and three results: first alarm, longest streak, number of streaks.
int main() {
    int n, needed, limit;
    cin >> n >> needed >> limit;
    int streak = 0;          // readings above the limit in a row, ending at this reading
    int longest = 0;
    int streaks = 0;
    int firstAlarm = -1;     // -1 means "no alarm yet"; this doubles as the flag
    for (int i = 1; i <= n; ++i) {
        int reading;
        cin >> reading;
        if (reading > limit) {
            if (streak == 0) ++streaks;                 // a new streak starts here
            ++streak;
            longest = max(longest, streak);
            if (streak == needed && firstAlarm == -1) firstAlarm = i;
        } else {
            streak = 0;                                 // the counter resets on a good reading
        }
    }
    cout << firstAlarm << " " << longest << " " << streaks << "\n";
}
