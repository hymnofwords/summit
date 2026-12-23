// BUGGY on purpose: using a "not found" -1 as an index.
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v = {4, 8, 15};
    // [region bug]
    int pos = -1;                        // "not found" unless the loop finds 16
    for (int i = 0; i < 3; i++) {
        if (v[i] == 16) pos = i;
    }
    std::cout << v[pos] << '\n';         // pos is still -1 here
    // [endregion]
    return 0;
}
