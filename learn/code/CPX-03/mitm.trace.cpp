#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Items 3, 9, 8, 4, 5, 7 with limit 20. Left half {3,9,8}, right half {4,5,7}.\n\n| left sum x | room 20 - x | best right sum that fits | total |\n|:---:|:---:|:---:|:---:|\n");
    vector<int> l{0,3,9,12,8,11,17,20}, r{0,4,5,9,7,11,12,16};
    sort(r.begin(), r.end());
    for (int x : l) { int y = *prev(upper_bound(r.begin(), r.end(), 20 - x)); printf("| %d | %d | %d | %d |\n", x, 20 - x, y, x + y); }
}
