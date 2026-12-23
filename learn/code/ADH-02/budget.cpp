// Speed targets for ADH-02.06: count the steps before writing the code.
#include <bits/stdc++.h>
using namespace std;

// [region budget]
// A rough step count for the cup game with `q` operations, half of them rotations.
const long long STEPS_PER_SECOND = 100'000'000;      // a safe rule of thumb for simple loop steps

long long naiveSteps(long long n, long long q) {
    long long rotations = q / 2, swaps = q - rotations;
    return rotations * n + swaps;                    // a rotate moves about n cups, a swap moves two
}
long long offsetSteps(long long n, long long q) {
    return n + q;                                    // one pass at the end, one step per operation
}
bool fits(long long steps, double seconds) {
    return steps <= (long long)(STEPS_PER_SECOND * seconds);
}
// [endregion]

int main() {
    cout << "| n | q | naive steps | fits in 1 s | offset steps | fits in 1 s |\n|---:|---:|---:|:---:|---:|:---:|\n";
    for (auto [n, q] : vector<pair<long long, long long>>{{100, 100}, {1000, 1000}, {10000, 10000}, {100000, 100000}, {200000, 200000}}) {
        long long a = naiveSteps(n, q), b = offsetSteps(n, q);
        cout << "| " << n << " | " << q << " | " << a << " | " << (fits(a, 1) ? "yes" : "no")
             << " | " << b << " | " << (fits(b, 1) ? "yes" : "no") << " |\n";
    }
}
