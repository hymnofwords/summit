#include <bits/stdc++.h>
using namespace std;
// Weighted DSU: pot[x] = height(x) - height(parent[x]).
int p[6], sz[6]; long long pot[6];
int find(int x) {
    if (p[x] == x) return x;
    int q = p[x], r = find(q);
    pot[x] += pot[q]; return p[x] = r;
}
string st() {
    string a, b;
    for (int i = 1; i <= 5; ++i) a += to_string(p[i]) + " ";
    for (int i = 1; i <= 5; ++i) b += to_string(pot[i]) + " ";
    return "| " + a + "| " + b + "|";
}
int main() {
    for (int i = 1; i <= 5; ++i) p[i] = i, sz[i] = 1, pot[i] = 0;
    printf("Five hikers, heights unknown. Each fact says how much taller hiker b is than hiker a. pot[x] is the height of x minus the height of its parent.\n\n");
    printf("| step | fact | result | parent | pot |\n|:---:|:---|:---|:---:|:---:|\n");
    struct F { int a, b; long long d; };
    int step = 0;
    for (F f : vector<F>{{1, 2, 5}, {3, 2, 1}, {3, 4, -4}, {1, 4, 0}, {1, 4, 2}}) {
        int ra = find(f.a), rb = find(f.b);
        string res;
        if (ra == rb) res = (pot[f.b] - pot[f.a] == f.d) ? "known already: consistent" : "CONTRADICTION: known gap is " + to_string(pot[f.b] - pot[f.a]);
        else {
            long long gap = f.d + pot[f.a] - pot[f.b];
            if (sz[ra] < sz[rb]) { p[ra] = rb; pot[ra] = -gap; sz[rb] += sz[ra]; res = "joined: root " + to_string(ra) + " under root " + to_string(rb); }
            else { p[rb] = ra; pot[rb] = gap; sz[ra] += sz[rb]; res = "joined: root " + to_string(rb) + " under root " + to_string(ra); }
        }
        printf("| %d | h%d - h%d = %lld | %s %s\n", ++step, f.b, f.a, f.d, res.c_str(), st().c_str());
    }
    find(1); find(2); find(3); find(4);
    printf("\nFacts 1 to 3 build one tree: hiker 2 is 5 taller than hiker 1, hiker 3 is 1 shorter than hiker 2, and hiker 4 is 4 shorter than hiker 3. So hiker 4 is 5 - 1 - 4 = 0 taller than hiker 1. Fact 4 repeats that and is accepted. Fact 5 claims a gap of 2, contradicts the known 0, and is refused; the table is unchanged.\n");
}
