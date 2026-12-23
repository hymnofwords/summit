#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    std::vector<int> a{2, 5, 9}, b{1, 4, 6};
    std::cout << "| Prices `2 5 9` receive counts | Total |\n|---|---|\n";
    do std::cout << "| `" << b[0] << ' ' << b[1] << ' ' << b[2] << "` | " << a[0] * b[0] + a[1] * b[1] + a[2] * b[2] << " |\n";
    while (std::next_permutation(b.begin(), b.end()));
}
