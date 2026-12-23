// Demo only: the midpoint (lo + hi) / 2 overflows int when lo + hi passes 2,147,483,647.
#include <iostream>
int main() {
    int lo, hi;
    std::cin >> lo >> hi;
    // [region bug]
    int mid = (lo + hi) / 2;          // lo + hi does not fit in an int
    // [endregion]
    std::cout << mid << '\n';
}
