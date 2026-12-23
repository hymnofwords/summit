#include <bits/stdc++.h>
using namespace std;
// A comparator that answers "true" for equal elements. The checking build of the library stops the program at once.
int main() {
    vector<int> v(50, 7);
    printf("sorting 50 equal numbers with a <= comparator ...\n");
    fflush(stdout);
    sort(v.begin(), v.end(), [](int a, int b) { return a <= b; });
    printf("finished\n");
}
