// Prints the memory tables for CON-01.04.
//   types  bytes per value and how many values fit in a 256 MB memory limit
//   grids  how much memory an n-by-n table of int needs
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>

int main() {
    std::string part;
    std::cin >> part;
    const long long limit = 256LL * 1024 * 1024;            // 256 MB as judges count it: 268,435,456 bytes
    if (part == "types") {
        std::printf("Memory limit 256 MB = %lld bytes.\n\n| Type | Bytes per value | Values that fit in 256 MB |\n|---|---:|---:|\n", limit);
        std::printf("| char, bool | %zu | %lld |\n", sizeof(char), limit / (long long)sizeof(char));
        std::printf("| int | %zu | %lld |\n", sizeof(int), limit / (long long)sizeof(int));
        std::printf("| long long | %zu | %lld |\n", sizeof(long long), limit / (long long)sizeof(long long));
        std::printf("| double | %zu | %lld |\n", sizeof(double), limit / (long long)sizeof(double));
        std::printf("| pair of int | %zu | %lld |\n", 2 * sizeof(int), limit / (long long)(2 * sizeof(int)));
    } else if (part == "grids") {
        std::printf("| Table of int | Bytes | Megabytes | Fits in 256 MB? |\n|---|---:|---:|---|\n");
        for (long long n : {1000LL, 5000LL, 8000LL, 10000LL, 100000LL}) {
            long long bytes = n * n * (long long)sizeof(int);
            std::printf("| %lld × %lld | %lld | %.1f | %s |\n", n, n, bytes, bytes / 1048576.0, bytes <= limit ? "yes" : "no");
        }
        long long side = 1;
        while ((side + 1) * (side + 1) * (long long)sizeof(int) <= limit) side++;
        std::printf("\nThe largest square table of int that fits: %lld × %lld.\n", side, side);
    }
    return 0;
}
