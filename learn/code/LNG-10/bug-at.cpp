// BUGGY on purpose: at() with a bad index and no try/catch.
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v = {4, 8, 15};
    std::cout << v.at(5) << '\n';        // throws std::out_of_range; nothing catches it
    return 0;
}
