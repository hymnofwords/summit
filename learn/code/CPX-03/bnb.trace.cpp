#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Capacity 10. Items as (weight, value): A (5,10), B (4,7), C (6,9), D (3,4), sorted by value per weight.\n\n| node | taken | weight | value | optimistic bound |\n|:---:|:---:|:---:|:---:|:---:|\n");
    printf("| start | none | 0 | 0 | 10 + 7 + 9 x 1/6 = 18.5 |\n| 1 | A | 5 | 10 | 10 + 7 + 9 x 1/6 = 18.5 |\n| 2 | A, B | 9 | 17 | 17 + 9 x 1/6 = 18.5 |\n| 3 | B | 4 | 7 | 7 + 9 = 16.0 |\n");
}
