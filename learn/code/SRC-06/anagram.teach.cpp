// Anagram windows, teaching version.
// Input: a text T, then a pattern P (lowercase letters). Output: how many windows of T (contiguous, length |P|)
// use exactly the letters of P, in any order.
#include <iostream>
#include <string>
#include <vector>

// [region solve]
int countAnagramWindows(const std::string& text, const std::string& pattern) {
    int n = (int)text.size(), m = (int)pattern.size();
    if (m > n) return 0;
    std::vector<int> diff(26, 0);                // diff[x] = (copies of x in the window) - (copies of x in the pattern)
    for (char ch : pattern) --diff[ch - 'a'];
    int wrong = 0;                               // how many letters have diff != 0
    for (int x = 0; x < 26; ++x) wrong += diff[x] != 0;
    auto change = [&](char ch, int delta) {      // update one letter and keep `wrong` in step
        int x = ch - 'a';
        if (diff[x] != 0) --wrong;
        diff[x] += delta;
        if (diff[x] != 0) ++wrong;
    };
    int count = 0;
    for (int r = 0; r < n; ++r) {
        change(text[r], +1);                     // the new letter enters on the right
        if (r >= m) change(text[r - m], -1);     // the old letter leaves on the left, once the window is full
        if (r >= m - 1 && wrong == 0) ++count;
    }
    return count;
}
// [endregion]

int main() {
    std::string text, pattern;
    std::cin >> text >> pattern;
    std::cout << countAnagramWindows(text, pattern) << "\n";
}
