#include <iostream>
#include "written.hpp"
int main() {
    long long a, b; int d;
    std::cin >> a >> b >> d;
    std::cout << written_in(a, b, d) << '\n';
}
