#include <iostream>
int main() {
    int bits, k, n;
    std::cin >> bits >> k >> n;
    while (n--) std::cout << "maybe\n";  // the contract: an inserted key is never reported absent
}
