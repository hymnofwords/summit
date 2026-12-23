// Fewest operations to build a number, teaching version.
// Start from 1. One operation is: add 1, or multiply by 2, or multiply by 3. Input: n. Output: the smallest number
// of operations that turns 1 into n.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
int fewestOperations(int n) {
    // steps[v] = fewest operations that turn 1 into v
    vector<int> steps(n + 1, 0);
    for (int v = 2; v <= n; ++v) {
        steps[v] = steps[v - 1] + 1;                         // the last operation was "add 1"
        if (v % 2 == 0) steps[v] = min(steps[v], steps[v / 2] + 1);   // ... or "multiply by 2"
        if (v % 3 == 0) steps[v] = min(steps[v], steps[v / 3] + 1);   // ... or "multiply by 3"
    }
    return steps[n];
}
// [endregion]

int main() {
    int n;
    cin >> n;
    cout << fewestOperations(n) << "\n";
}
