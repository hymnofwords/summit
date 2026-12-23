#include <iostream>
#include <map>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    long long total = 0;
    for (int l = 0; l < n; ++l) {
        std::map<int, int> count;
        int odd = 0;
        for (int r = l; r < n; ++r) {
            odd += (++count[a[r]] % 2 == 1) ? 1 : -1;
            total += odd == 0;
        }
    }
    std::cout << total << '\n';
}
