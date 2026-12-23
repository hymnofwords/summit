// Prints the capacity trace for LNG-10.02: 17 push_backs into a real std::vector<int>.
// A change of capacity means the vector moved to a new block and carried every old element across.
#include <iostream>
#include <vector>
int main() {
    std::vector<int> v;
    long long totalCarried = 0;
    std::cout << "| Push number | size() after | capacity() after | Moved to a new block? | Elements carried in this push | Carried so far | Twice the pushes |\n";
    std::cout << "|---:|---:|---:|:---:|---:|---:|---:|\n";
    for (int k = 1; k <= 17; k++) {
        std::size_t oldCapacity = v.capacity();
        std::size_t oldSize = v.size();
        v.push_back(k);
        bool moved = v.capacity() != oldCapacity;
        long long carried = moved ? static_cast<long long>(oldSize) : 0;
        totalCarried += carried;
        std::cout << "| " << k << " | " << v.size() << " | " << v.capacity() << " | " << (moved ? "yes" : "no")
                  << " | " << carried << " | " << totalCarried << " | " << 2 * k << " |\n";
    }
}
