#include <cstdio>
int main() {
    std::puts("Weights A=4, B=5, C=6, D=3. Each row is the best total for one choice inside a bag.");
    std::puts("");
    std::puts("| bag | choice in bag | best |");
    std::puts("|:---:|:---:|:---:|");
    std::puts("| B C D | nothing | 4 |");
    std::puts("| B C D | C | 10 |");
    std::puts("| B C D | D | 3 |");
    std::puts("| B C D | B | 5 |");
    std::puts("| B C D | B and D | 8 |");
    std::puts("| C D | nothing | 5 |");
    std::puts("| C D | D | 8 |");
    std::puts("| C D | C | 10 |");
    std::puts("| D | nothing | 10 |");
    std::puts("| D | D | 8 |");
}
