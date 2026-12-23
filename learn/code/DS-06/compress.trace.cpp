#include <bits/stdc++.h>
using namespace std;
// Path compression on a chain of six cities: parent[1]=2, parent[2]=3, ..., parent[5]=6, and 6 is the root.
int parent[7];
string row(const char* what) {
    string s = "| " + string(what) + " |";
    for (int i = 1; i <= 6; ++i) s += " " + to_string(parent[i]);
    return s + " |\n";
}
int hops = 0;
int findFull(int x) {
    if (parent[x] == x) return x;
    ++hops;
    return parent[x] = findFull(parent[x]);
}
int main() {
    for (int i = 1; i <= 6; ++i) parent[i] = i < 6 ? i + 1 : 6;
    printf("Six cities in a chain: 1 points to 2, 2 to 3, and so on, and city 6 is the root. The table shows parent[1] to parent[6].\n\n");
    printf("| moment | parent of 1 2 3 4 5 6 |\n|:---|:---:|\n");
    printf("%s", row("start").c_str());
    hops = 0;
    int r = findFull(1);
    printf("%s", row("after find(1) with compression").c_str());
    printf("\nfind(1) climbed %d links to reach root %d, and every city on the way now points straight at it.\n\n", hops, r);
    printf("| next call | links climbed |\n|:---|:---:|\n");
    for (int x : {1, 3, 5, 6}) {
        hops = 0;
        findFull(x);
        printf("| find(%d) | %d |\n", x, hops);
    }
    printf("\nThe first call paid for the whole chain. Every later call needs at most one link.\n");
}
