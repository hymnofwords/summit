#include <algorithm>
#include <ext/rope>
#include <iostream>
#include <string>
#include <vector>
#include "pbds.hpp"

// [region pbds-basic]
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using OrderedSet = __gnu_pbds::tree<int, __gnu_pbds::null_type, std::less<int>, __gnu_pbds::rb_tree_tag,
                                    __gnu_pbds::tree_order_statistics_node_update>;
// [endregion]

void basic() {
    // [region pbds-use]
    OrderedSet s;
    for (int x : {40, 10, 30, 20, 30}) s.insert(x);  // the second 30 is ignored
    std::cout << s.size() << '\n';                    // 4
    std::cout << *s.find_by_order(0) << '\n';         // 10: position 0
    std::cout << *s.find_by_order(2) << '\n';         // 30: position 2
    std::cout << s.order_of_key(30) << '\n';          // 2: keys smaller than 30
    std::cout << s.order_of_key(25) << '\n';          // 2: 25 need not be there
    std::cout << (s.find_by_order(4) == s.end()) << '\n';  // 1: no position 4
    // [endregion]
}

void rope_demo() {
    // [region rope]
    __gnu_cxx::rope<char> text("treehouse");
    __gnu_cxx::rope<char> piece = text.substr(0, 4);  // "tree"
    text.erase(0, 4);                                 // "house"
    text.insert(5, piece);                            // "housetree"
    std::cout << text.c_str() << '\n';
    // [endregion]
}

int main() {
    basic();
    rope_demo();
}
