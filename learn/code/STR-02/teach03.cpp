#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string pattern = "abacab";
    std::string text = "abacabacab";

    std::vector<int> pi(pattern.size(), 0);
    for (int i = 1; i < static_cast<int>(pattern.size()); ++i) {
        int matched = pi[i - 1];                       // longest border just before i
        while (matched > 0 && pattern[i] != pattern[matched])
            matched = pi[matched - 1];                 // try the next shorter border
        if (pattern[i] == pattern[matched]) ++matched; // the border grows by one
        pi[i] = matched;
    }

    int matched = 0;
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        while (matched > 0 && text[i] != pattern[matched]) matched = pi[matched - 1];
        if (text[i] == pattern[matched]) ++matched;
        if (matched == static_cast<int>(pattern.size())) {
            std::cout << "found at " << i - matched + 1 << '\n';
            matched = pi[matched - 1];                 // overlaps still count
        }
    }
}
