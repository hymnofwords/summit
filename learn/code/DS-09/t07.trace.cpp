#include "trace.hpp"
#include "acl_demo.hpp"
int main() {
    AclSumTree s = make_tree(office);
    std::cout << "| Call | Result |\n|---|---|\n";
    std::cout << "| prod(2, 7).sum | " << s.prod(2, 7).sum << " |\n";
    s.apply(2, 7, 5);
    std::cout << "| apply(2, 7, 5) | |\n| prod(2, 7).sum | " << s.prod(2, 7).sum << " |\n";
    std::cout << "| prod(3, 5).sum | " << s.prod(3, 5).sum << " |\n";
    std::cout << "| all_prod().sum | " << s.all_prod().sum << " |\n";
    std::cout << "| get(6).sum | " << s.get(6).sum << " |\n";
    std::cout << "| max_right(0, sum <= 30) | " << s.max_right(0, [](Block b) { return b.sum <= 30; }) << " |\n";
    std::cout << "| min_left(8, sum <= 20) | " << s.min_left(8, [](Block b) { return b.sum <= 20; }) << " |\n";
    std::cout << "| prod(4, 4).sum | " << s.prod(4, 4).sum << " |\n";
}
