#include <bits/stdc++.h>
using namespace std;
// Sets of 3 distinct numbers from 1..6 with sum 10. Every call: the bounds on the sum that can still be reached.
int M = 6, calls = 0, found = 0;
long long count(int next, int left, int need, int depth) {
    int smallest = left * next + left * (left - 1) / 2, largest = left * M - left * (left - 1) / 2;
    ++calls;
    printf("| %d | %s%d | %d | %d | %d..%d | ", calls, string(2 * depth, ' ').c_str(), next, left, need, left ? smallest : 0, left ? largest : 0);
    if (left == 0) { printf("%s |\n", need == 0 ? "a set is complete: counts" : "wrong sum"); found += need == 0; return need == 0; }
    if (need < smallest || need > largest) { printf("cut: %d is outside %d..%d |\n", need, smallest, largest); return 0; }
    printf("go on |\n");
    long long total = 0;
    for (int x = next; x <= M - left + 1; ++x) total += count(x + 1, left - 1, need - x, depth + 1);
    return total;
}
int main() {
    printf("| call | next | left | need | reachable sums | decision |\n|---:|---:|---:|---:|:---:|---|\n");
    long long r = count(1, 3, 10, 0);
    printf("\n%lld sets, found with %d calls\n", r, calls);
}
