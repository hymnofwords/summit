// Reachable numbers, teaching version: an implicit graph with no stored edges.
// Input: N (1 <= N <= 10^6). From a number x you may move to 2x or to x + 3, as long as the new number is at most N.
// Output: how many numbers from 1 to N can be reached from 1 (1 itself counts).
#include <iostream>
#include <vector>

// [region solve]
// The edges are not stored: the neighbours of x are computed when they are needed.
int neighbours(int x, int limit, int out[2]) {
    int count = 0;
    if (2LL * x <= limit) out[count++] = 2 * x;
    if (x + 3 <= limit) out[count++] = x + 3;
    return count;
}

int countReachable(int limit) {
    std::vector<bool> seen(limit + 1, false);
    std::vector<int> stack = {1};
    seen[1] = true;
    int reached = 1;
    while (!stack.empty()) {
        int x = stack.back();
        stack.pop_back();
        int next[2];
        int k = neighbours(x, limit, next);
        for (int i = 0; i < k; ++i)
            if (!seen[next[i]]) { seen[next[i]] = true; ++reached; stack.push_back(next[i]); }
    }
    return reached;
}
// [endregion]

int main() {
    int limit;
    std::cin >> limit;
    std::cout << countReachable(limit) << "\n";
}
