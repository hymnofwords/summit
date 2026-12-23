#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Segment AB from (0,0) to (4,4) and segment CD from (0,4) to (4,0).\n\n| test | cross product | sign |\n|:---|:---:|:---:|\n");
    auto cr = [](int ax, int ay, int bx, int by) { return ax * by - ay * bx; };
    int o1 = cr(4, 4, 0, 4), o2 = cr(4, 4, 4, 0), o3 = cr(4, -4, 0, -4), o4 = cr(4, -4, 4, 0);
    printf("| C against AB | %d | + |\n| D against AB | %d | - |\n| A against CD | %d | - |\n| B against CD | %d | + |\n", o1, o2, o3, o4);
    printf("\nBoth pairs have opposite signs, so the segments cross.\n");
}
