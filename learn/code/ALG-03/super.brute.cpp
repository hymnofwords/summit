#include <iostream>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> items(m);
    for (int& x : items) std::cin >> x;
    for (int want = 0; want < (1 << n); ++want) {
        int c = 0;
        for (int x : items) c += (x & want) == want;
        std::cout << c << ' ';
    }
    std::cout << '\n';
}
