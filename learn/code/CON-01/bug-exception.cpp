// CON-01.05 Runtime error from an exception: .at() checks the index and throws when it is wrong.
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> ages(n);
    for (int i = 0; i < n; i++) std::cin >> ages.at(i);
    int total = 0;
    for (int i = 0; i <= n; i++) total += ages.at(i) < 12 ? 5 : 9;   // bug: i <= n, so .at(n) throws
    std::cout << total << "\n";
    return 0;
}
