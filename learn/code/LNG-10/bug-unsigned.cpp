// BUGGY on purpose: subtracting from size() on an empty vector.
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v;                  // empty: size() is 0
    long long total = 0;
    // [region bug]
    for (int i = 0; i < v.size() - 1; i++) {   // 0 - 1 on an unsigned number wraps around to a huge value
        total += v[i];
    }
    // [endregion]
    std::cout << total << '\n';
    return 0;
}
