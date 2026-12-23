// CON-01.04 "The sum of n over all test cases does not exceed 200000."
// 100000 test cases of size 2 each. Version A clears a full array of 200001 counters for every
// test case; version B clears only the n counters the test case used. Run by hand: it times both.
#include <chrono>
#include <cstdio>
#include <vector>
int main() {
    const int tests = 100000, n = 2, maxValue = 200000;
    std::vector<int> count(maxValue + 1, 0);
    long long answer = 0;
    auto start = std::chrono::steady_clock::now();
    for (int t = 0; t < tests; t++) {
        for (int v = 0; v <= maxValue; v++) count[v] = 0;           // A: clear everything, every time
        for (int i = 0; i < n; i++) answer += ++count[(t + i) % maxValue];
    }
    double a = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    start = std::chrono::steady_clock::now();
    for (int t = 0; t < tests; t++) {
        int used[n];
        for (int i = 0; i < n; i++) { used[i] = (t + i) % maxValue; answer += ++count[used[i]]; }
        for (int i = 0; i < n; i++) count[used[i]] = 0;               // B: undo only what this test touched
    }
    double b = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    std::printf("A (clear all %d counters per test): %.3f s\nB (clear only the used ones): %.6f s\n(checksum %lld)\n", maxValue + 1, a, b, answer);
}
