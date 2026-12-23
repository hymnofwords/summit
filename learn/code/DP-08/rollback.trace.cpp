#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("A path root, child, grandchild: push a line going down, undo going up.\n\n| step | lines present | changes logged |\n|:---|:---|:---:|\n");
    printf("| enter root | A | 1 |\n| enter child | A, B | 2 |\n| enter grandchild | A, B, C | 3 |\n| leave grandchild | A, B | 2 |\n| leave child | A | 1 |\n\nThe counts are of an example where each line wins at one node.\n");
}
