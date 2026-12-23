#include <iostream>
#include <string>
std::string a, b, c;
bool go(std::size_t i, std::size_t j, std::size_t k) {
    if (k == c.size()) return i == a.size() && j == b.size();
    return (i < a.size() && a[i] == c[k] && go(i + 1, j, k + 1)) || (j < b.size() && b[j] == c[k] && go(i, j + 1, k + 1));
}
int main() {
    std::cin >> a >> b >> c;
    std::cout << (go(0, 0, 0) ? "YES" : "NO") << '\n';
}
