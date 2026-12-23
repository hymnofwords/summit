#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Range 0..7. Inserting y = x, then y = 6 - x.\n\n| node range | middle | kept line | pushed down |\n|:---:|:---:|:---:|:---:|\n");
    printf("| 0..7 | 3 | y = x (3 <= 3) | y = 6 - x to the right half |\n| 4..7 | 5 | y = 6 - x | nothing: empty before |\n");
}
