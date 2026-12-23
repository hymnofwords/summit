// Longest run after flips, teaching version.
// Input: n k, then a string of n characters '0' and '1'. You may flip at most k zeros to ones.
// Output: the length of the longest run of ones you can get.
#include <algorithm>
#include <iostream>
#include <string>

// [region solve]
// A window can become all ones when it holds at most k zeros. Removing elements keeps that true, so for every
// right end we shrink from the left while there are too many zeros, and the best window is the longest one seen.
int longestAfterFlips(const std::string& s, int k) {
    int best = 0, zeros = 0, l = 0;
    for (int r = 0; r < (int)s.size(); ++r) {
        if (s[r] == '0') ++zeros;
        while (zeros > k) {                      // too many zeros: shrink from the left
            if (s[l] == '0') --zeros;
            ++l;
        }
        best = std::max(best, r - l + 1);
    }
    return best;
}
// [endregion]

int main() {
    int n, k;
    std::string s;
    std::cin >> n >> k >> s;
    std::cout << longestAfterFlips(s, k) << "\n";
}
