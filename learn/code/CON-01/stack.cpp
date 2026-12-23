// CON-01.04 How deep can recursion go before the stack runs out on this machine?
// Run by hand: stack.exe 100000000. It prints the depth every 1000 calls; when the stack is
// full the program crashes, and the last number printed shows roughly how deep it got.
#include <cstdio>
#include <cstdlib>
long long dive(long long depth, long long stopAt) {
    volatile char padding[64];                   // each call uses some stack, as a real function would
    padding[0] = (char)depth;
    if (depth % 1000 == 0) { std::printf("%lld\n", depth); std::fflush(stdout); }
    if (depth == stopAt) return 0;
    return dive(depth + 1, stopAt) + padding[0];
}
int main(int, char** argv) {
    dive(1, std::atoll(argv[1]));
    return 0;
}
