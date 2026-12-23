// Next free seat, teaching version: union-find where "taken" means "look at the next seat".
// Input: n q, then q requests p. Output: for each request the first free seat at or after p, or 0 if none; that seat is then taken.
#include <iostream>
#include <vector>
// [region solve]
// next_free[x] is x itself while seat x is free, otherwise a seat further right to look at.
struct NextFree {
    std::vector<int> link;
    explicit NextFree(int n) : link(n + 2) {
        for (int i = 0; i < n + 2; ++i) link[i] = i;        // seat n+1 is a sentinel that is never taken
    }
    int find(int x) {                                       // first free seat at or after x, with path compression
        while (link[x] != x) {
            link[x] = link[link[x]];
            x = link[x];
        }
        return x;
    }
    void take(int x) { link[x] = x + 1; }
};
// [endregion]

int main() {
    int n, q;
    std::cin >> n >> q;
    NextFree seats(n);
    while (q--) {
        int p;
        std::cin >> p;
        int s = seats.find(p);
        if (s == n + 1) {
            std::cout << 0 << "\n";
        } else {
            std::cout << s << "\n";
            seats.take(s);
        }
    }
}
