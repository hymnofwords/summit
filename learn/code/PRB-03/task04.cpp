#include <iostream>
int main() {
    long long d, percent;
    std::cin >> d >> percent;
    // Grow k until the chance that all differ is at most 1 - percent/100.
    double different = 1;
    long long k = 0;
    while (different * 100 > 100 - percent + 1e-9) different *= static_cast<double>(d - k++) / static_cast<double>(d);
    std::cout << k << '\n';
}
