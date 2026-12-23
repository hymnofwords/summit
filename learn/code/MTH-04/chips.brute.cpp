// Moves in the opposite order (right-most ready cell first), and checks the formula.
#include <iostream>
#include <vector>
int main() {
    int k;
    std::cin >> k;
    std::vector<int> c(2 * k + 3, 0);
    int mid = k + 1;
    c[mid] = k;
    long long moves = 0;
    for (;;) {
        int i = static_cast<int>(c.size()) - 2;
        while (i > 0 && c[i] < 2) --i;
        if (i == 0) break;
        c[i] -= 2, ++c[i - 1], ++c[i + 1], ++moves;
    }
    long long l = 0, r = 0, s = 0;
    for (int i = 0; i < static_cast<int>(c.size()); ++i) {
        if (i < mid) l += c[i];
        if (i > mid) r += c[i];
        s += static_cast<long long>(i - mid) * (i - mid) * c[i];
    }
    long long h = k / 2;
    if (moves != h * (h + 1) * (2 * h + 1) / 6) moves = -1;
    std::cout << moves << ' ' << l << ' ' << r << ' ' << s << '\n';
}
