// Depth-first search in dictionary order, with no clever test.
#include <array>
#include <iostream>
#include <string>
std::array<int, 3> c{};
std::string w;
int total;
bool go() {
    if (static_cast<int>(w.size()) == total) return true;
    for (int k = 0; k < 3; ++k) {
        char ch = static_cast<char>('a' + k);
        if (c[k] == 0 || (!w.empty() && w.back() == ch)) continue;
        --c[k];
        w += ch;
        if (go()) return true;
        w.pop_back();
        ++c[k];
    }
    return false;
}
int main() {
    std::cin >> c[0] >> c[1] >> c[2];
    total = c[0] + c[1] + c[2];
    bool ok = go();
    std::cout << (ok && !w.empty() ? w : "-1") << '\n';
}
