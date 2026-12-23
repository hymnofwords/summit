// Lamp panel, teaching version: an implicit graph whose nodes are lamp patterns.
// Input: n and k (1 <= n <= 20, 1 <= k <= 20), then k lines, each with a string of n characters '0'/'1': the lamps that button toggles.
// All lamps start off. Output: how many different patterns can be made by pressing buttons (any number of times, any order).
#include <iostream>
#include <string>
#include <vector>

// [region solve]
int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> button(k, 0);
    for (int& b : button) {
        std::string s;
        std::cin >> s;
        for (int i = 0; i < n; ++i) if (s[i] == '1') b |= 1 << i;
    }
    std::vector<bool> seen(1 << n, false);
    std::vector<int> stack = {0};                              // the pattern with all lamps off
    seen[0] = true;
    int patterns = 1;
    while (!stack.empty()) {
        int state = stack.back();
        stack.pop_back();
        for (int b : button) {                                // the neighbours of a pattern: one toggle of each button
            int next = state ^ b;
            if (!seen[next]) { seen[next] = true; ++patterns; stack.push_back(next); }
        }
    }
    std::cout << patterns << "\n";
}
// [endregion]
