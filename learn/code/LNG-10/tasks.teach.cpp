// Everyday array tasks, teaching version.
// Input: n (1 <= n <= 1000), then n daily step counts (each between -10^9 and 10^9,
// negative values allowed so the code is tested on them), then a goal g.
// Output, one line each:
//   1. the total
//   2. the largest value and the first index where it occurs
//   3. the smallest value and the first index where it occurs
//   4. how many values are >= g
//   5. the first index whose value is >= g, or -1 if there is none
//   6. YES if the values never go down (each one >= the one before), else NO
//   7. the longest run of consecutive days with value >= g
//   8. the values in reverse order (reversed in place)
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> steps(n);
    for (int i = 0; i < n; i++) std::cin >> steps[i];
    long long goal;
    std::cin >> goal;

    // [region scan]
    long long total = 0;                 // invariant: total of steps[0..i-1]
    long long best = steps[0];           // invariant: largest of steps[0..i-1] (start from a real value)
    int bestDay = 0;                     //            and the first index where it occurs
    long long worst = steps[0];
    int worstDay = 0;
    int goalDays = 0;                    // invariant: how many of steps[0..i-1] are >= goal
    int firstGoalDay = -1;               // -1 means "not found yet"
    for (int i = 0; i < n; i++) {
        total += steps[i];
        if (steps[i] > best) {           // strictly greater: a tie keeps the earlier day
            best = steps[i];
            bestDay = i;
        }
        if (steps[i] < worst) {
            worst = steps[i];
            worstDay = i;
        }
        if (steps[i] >= goal) {
            goalDays++;
            if (firstGoalDay == -1) firstGoalDay = i;   // only the first success is recorded
        }
    }
    // [endregion]

    // [region sorted]
    bool neverDown = true;
    for (int i = 1; i < n; i++) {        // compare each day with the day before it; starts at 1
        if (steps[i] < steps[i - 1]) {
            neverDown = false;
            break;                       // one counterexample is enough
        }
    }
    // [endregion]

    // [region streak]
    int currentRun = 0;                  // length of the run of goal days ending at day i
    int longestRun = 0;                  // longest run seen so far
    for (int i = 0; i < n; i++) {
        if (steps[i] >= goal) {
            currentRun++;
        } else {
            currentRun = 0;              // the run is broken
        }
        if (currentRun > longestRun) longestRun = currentRun;  // checked every day, not only on a break
    }
    // [endregion]

    // [region reverse]
    for (int i = 0; i < n / 2; i++) {    // only the first half: each swap fixes two positions
        int j = n - 1 - i;               // the partner of i, counted from the other end
        long long tmp = steps[i];
        steps[i] = steps[j];
        steps[j] = tmp;
    }
    // [endregion]

    std::cout << total << '\n';
    std::cout << best << ' ' << bestDay << '\n';
    std::cout << worst << ' ' << worstDay << '\n';
    std::cout << goalDays << '\n';
    std::cout << firstGoalDay << '\n';
    std::cout << (neverDown ? "YES" : "NO") << '\n';
    std::cout << longestRun << '\n';
    for (int i = 0; i < n; i++) std::cout << steps[i] << (i + 1 < n ? ' ' : '\n');
    return 0;
}
