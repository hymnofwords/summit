#include <cstdio>
int main() {
    printf("Powers of 2 modulo 12.\n\n| e | 2^e | 2^e mod 12 |\n|:---:|:---:|:---:|\n");
    for (int e = 0; e <= 8; ++e) printf("| %d | %d | %d |\n", e, 1 << e, (1 << e) % 12);
}
