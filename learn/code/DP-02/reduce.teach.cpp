// Shrinking number, teaching version: from n, one move subtracts 1, or halves an even number, or divides a multiple of 3 by 3.
// Input: n. Output: the fewest moves to reach 1.
#include <algorithm>
#include <iostream>
#include <unordered_map>
using namespace std;
// [region solve]
// fewest(n) memoised on the values actually reached. To halve n, first subtract n % 2 times to make it even; to divide by 3,
// subtract n % 3 times. Subtracting 1 in between more often never helps, so only the values floor(n / 2) and floor(n / 3) are needed.
unordered_map<long long, long long> memo;
long long fewest(long long n) {
    if (n <= 1) return 0;
    auto found = memo.find(n);
    if (found != memo.end()) return found->second;
    long long best = min(n % 2 + 1 + fewest(n / 2), n % 3 + 1 + fewest(n / 3));
    return memo[n] = best;
}
// [endregion]

int main() {
    long long n;
    cin >> n;
    cout << fewest(n) << "\n";
}
