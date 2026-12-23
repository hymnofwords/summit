#include <cstdio>
#include <cstdlib>
#include "treap.hpp"
// Heights after inserting 1..n in increasing order, with three kinds of ticket.
struct Chooser {
    Treap s;
    void add(int x, unsigned ticket) {
        auto [a, b] = s.split(s.root, x);
        int v = s.make(x);
        s.t[v].pri = ticket;
        s.root = s.merge(s.merge(a, v), b);
    }
};
int main() {
    std::printf("| n | mt19937 tickets | rand() tickets | tickets 1, 2, 3, ... |\n|---:|---:|---:|---:|\n");
    for (int n : {1000, 4000, 16000}) {
        Treap good;
        Chooser weak, bad;
        std::srand(1);
        for (int i = 1; i <= n; ++i) {
            good.insert(i);
            weak.add(i, static_cast<unsigned>(std::rand()));
            bad.add(i, static_cast<unsigned>(i));
        }
        std::printf("| %d | %d | %d | %d |\n", n, good.height(good.root), weak.s.height(weak.s.root), bad.s.height(bad.s.root));
    }
    Treap big;
    for (int i = 1; i <= 1000000; ++i) big.insert(i);
    std::printf("\nRAND_MAX is %d here. One million sorted keys with mt19937 tickets give height %d.\n", RAND_MAX, big.height(big.root));
}
