#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("banana: each suffix brings its length minus the letters shared with the one before.\n\n| suffix | length | shared | new |\n|:---|:---:|:---:|:---:|\n"); printf("| a | 1 | 0 | 1 |\n"); printf("| ana | 3 | 1 | 2 |\n"); printf("| anana | 5 | 3 | 2 |\n"); printf("| banana | 6 | 0 | 6 |\n"); printf("| na | 2 | 0 | 2 |\n"); printf("| nana | 4 | 2 | 2 |\n"); 
}
