#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("A triangle 1-2, 2-3, 3-1; edges removed in that order.\n\n| backwards step | edges present | groups reported |\n|:---|:---|:---:|\n");
    printf("| after all removals | none | 3 |\n| put back 3-1 | 3-1 | 2 |\n| put back 2-3 | 3-1, 2-3 | 1 |\n\nRead upwards: the answers in time order are 1, 2, 3.\n");
}
