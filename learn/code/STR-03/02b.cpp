#include <iostream>
#include <vector>
int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    long long c = 0;
    for (int& x : a) std::cin >> x;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) c += (a[i] ^ a[j]) < k;
    std::cout << c << "\n";
}
