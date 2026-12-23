// Prints the trace table for LNG-10.01: where each element of an int array sits in memory.
// Byte offsets are measured from the program's real addresses, not typed by hand.
#include <iostream>
int main() {
    int temps[7] = {18, 21, 19, 24, 25, 22, 17};
    const char* start = reinterpret_cast<const char*>(&temps[0]);
    std::cout << "| Index i | Value temps[i] | Bytes from the start of the array | Bytes ÷ sizeof(int) |\n";
    std::cout << "|---:|---:|---:|---:|\n";
    for (int i = 0; i < 7; i++) {
        long long offset = reinterpret_cast<const char*>(&temps[i]) - start;
        std::cout << "| " << i << " | " << temps[i] << " | " << offset << " | " << offset / (long long)sizeof(int) << " |\n";
    }
    std::cout << "\nsizeof(int) on this machine: " << sizeof(int) << " bytes. sizeof(temps): " << sizeof(temps)
              << " bytes. Length computed as sizeof(temps) / sizeof(temps[0]): " << sizeof(temps) / sizeof(temps[0]) << ".\n";
}
