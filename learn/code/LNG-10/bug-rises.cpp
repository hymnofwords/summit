// The BUGGY first attempt at the rises example. Do not copy: it reads one element past the end.
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> t(n);
    for (int i = 0; i < n; i++) std::cin >> t[i];
    // [region bug]
    int rises = 0;
    for (int i = 0; i < n; i++) {        // compares day i with day i + 1 ...
        if (t[i + 1] > t[i]) rises++;    // ... so the last round reads t[n], which does not exist
    }
    // [endregion]
    std::cout << rises << '\n';
    return 0;
}
