#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Array 1 2 3 4, rebuild after 2 changes.\n\n| operation | prefix sums | pending list | answer |\n|:---|:---|:---|:---:|\n| start | 0 1 3 6 10 | empty | - |\n");
    printf("| add 10 at position 1 | 0 1 3 6 10 | (1,+10) | - |\n");
    printf("| sum 0..3 | 0 1 3 6 10 | (1,+10) | %d |\n", 10 + 10);
    printf("| add 5 at position 3 | rebuilt: 0 1 13 16 25 | empty | - |\n");
    printf("| sum 1..2 | 0 1 13 16 25 | empty | %d |\n", 16 - 1);
}
