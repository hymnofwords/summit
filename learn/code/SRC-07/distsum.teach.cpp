// Distinct numbers with a given sum, teaching version.
// Input: M, k and S (1 <= k <= M <= 30, 1 <= S <= 500). Output: the number of sets of exactly k distinct integers from 1..M with sum S.
#include <iostream>

// [region solve]
typedef long long ll;
int M;

// Choose the numbers in increasing order, so each set is built exactly once.
// "next" is the smallest number still allowed, "left" how many numbers remain to choose, "need" the sum they must reach.
ll count(int next, int left, int need) {
    if (left == 0) return need == 0;
    // The smallest sum of "left" numbers from next..M is next + (next+1) + ...; the largest is M + (M-1) + ...
    int smallest = left * next + left * (left - 1) / 2;
    int largest = left * M - left * (left - 1) / 2;
    if (need < smallest || need > largest) return 0;           // no way to finish: cut the branch
    ll total = 0;
    for (int x = next; x <= M - left + 1; ++x) total += count(x + 1, left - 1, need - x);
    return total;
}
// [endregion]

int main() {
    int k, S;
    std::cin >> M >> k >> S;
    std::cout << count(1, k, S) << "\n";
}
