#include <bits/stdc++.h>
using namespace std;
int main() {
    int n = 8;
    vector<int> ring = {1};
    for (int v = 2; v <= n; v += 2) ring.push_back(v);
    for (int v = (n % 2 == 1 ? n : n - 1); v >= 3; v -= 2) ring.push_back(v);
    printf("n = %d. Ring read from the seat holding 1:\n\n| seat | number | next number (the last seat is followed by the first) | difference |\n|---:|---:|---:|---:|\n", n);
    for (int i = 0; i < n; ++i) printf("| %d | %d | %d | %d |\n", i + 1, ring[i], ring[(i + 1) % n], abs(ring[i] - ring[(i + 1) % n]));
    printf("\nEvery difference is 1 or 2. The 1s sit at the start (1 to 2) and at the turn (8 to 7); everywhere else the ring hops over a number of the other parity.\n");
}
