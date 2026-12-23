#include <cstdio>
int main() {
    std::puts("Ring A-B-C-D-A, eliminated in the order A, B, C, D.");
    std::puts("");
    std::puts("| step | removed | bag | fill edge | parent bag |");
    std::puts("|:---:|:---:|:---:|:---:|:---:|");
    std::puts("| 1 | A | A B D | B-D | 2 |");
    std::puts("| 2 | B | B C D | none | 3 |");
    std::puts("| 3 | C | C D | none | 4 |");
    std::puts("| 4 | D | D | none | root |");
}
