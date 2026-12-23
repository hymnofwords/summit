#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string s = "abacabab";
    std::vector<int> pi(s.size(), 0);
    std::cout << "| i | new letter | borders tried (length: letter after it) | pi[i] | border |\n|---|---|---|---|---|\n";
    std::cout << "| 0 | a | none: a one-letter string has no proper border | 0 | |\n";
    for (int i = 1; i < static_cast<int>(s.size()); ++i) {
        int k = pi[i - 1];
        std::string tried = std::to_string(k) + ": " + s[k];
        while (k > 0 && s[i] != s[k]) {
            k = pi[k - 1];
            tried += " then " + std::to_string(k) + ": " + s[k];
        }
        if (s[i] == s[k]) ++k;
        pi[i] = k;
        std::cout << "| " << i << " | " << s[i] << " | " << tried << " | " << k << " | " << s.substr(0, k) << " |\n";
    }
}
