#include "trace.hpp"
#include "lazy_min.hpp"
int main() {
    RangeAddMin m(office);
    std::cout << "| Operation | Answer |\n|---|---|\n";
    std::cout << "| minimum of [2, 6] | " << m.query(2, 6) << " |\n";
    m.add(2, 6, 5);
    std::cout << "| add 5 to [2, 6] | |\n| minimum of [2, 6] | " << m.query(2, 6) << " |\n";
    std::cout << "| minimum of [0, 7] | " << m.query(0, 7) << " |\n";
    m.add(0, 0, -10);
    std::cout << "| add -10 to [0, 0] | |\n| minimum of [0, 7] | " << m.query(0, 7) << " |\n";
}
