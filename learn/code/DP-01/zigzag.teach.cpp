// Longest zigzag subsequence, teaching version.
// Input: n, then n integers. A subsequence keeps some of the numbers in their original order. It is a zigzag if the
// differences between neighbouring kept numbers are non-zero and alternate in sign (up, down, up, ... or down, up, ...).
// A single number is a zigzag. Output the length of the longest zigzag subsequence.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
int longestZigzag(const vector<long long>& a) {
    // after looking at the first i numbers:
    //   up   = length of the best zigzag whose last step goes up (or that is a single number)
    //   down = length of the best zigzag whose last step goes down (or that is a single number)
    int up = 1, down = 1;
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i] > a[i - 1]) up = down + 1;                  // a rise can follow any zigzag that ended with a fall
        else if (a[i] < a[i - 1]) down = up + 1;
    }
    return max(up, down);
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << longestZigzag(a) << "\n";
}
