// Can the line c be produced by taking letters in turn from the fronts of a and b?
#include <iostream>
#include <string>
#include <vector>

// [region main]
int main() {
    std::string a, b, c;
    std::cin >> a >> b >> c;
    bool fits = c.size() == a.size() + b.size();
    std::vector<char> can(b.size() + 1, 0);            // can[j] for the current i
    for (std::size_t i = 0; fits && i <= a.size(); ++i) {
        for (std::size_t j = 0; j <= b.size(); ++j) {
            if (i == 0 && j == 0) { can[j] = 1; continue; }
            bool fromA = i > 0 && can[j] && a[i - 1] == c[i + j - 1];       // k = i + j - 1
            bool fromB = j > 0 && can[j - 1] && b[j - 1] == c[i + j - 1];
            can[j] = fromA || fromB;
        }
    }
    std::cout << (fits && can[b.size()] ? "YES" : "NO") << '\n';
}
// [endregion]
