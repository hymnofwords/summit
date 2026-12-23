// Known height gaps, teaching version: weighted union-find, pot[x] = (height of x) - (height of its root).
// Input: n q, then q operations.
//   1 a b d : a new fact "height(b) - height(a) = d". Print YES if it fits what is known (or adds new knowledge),
//             NO if it contradicts known facts; a contradicting fact is ignored.
//   2 a b   : print height(b) - height(a) if it is known, otherwise ?.
#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>
// [region solve]
struct WeightedDSU {
    std::vector<int> parent, size;
    std::vector<long long> pot;                             // pot[x] = height(x) - height(parent[x]); after find, relative to the root
    explicit WeightedDSU(int n) : parent(n + 1), size(n + 1, 1), pot(n + 1, 0) {
        std::iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        if (parent[x] == x) return x;
        int p = parent[x];
        int root = find(p);
        pot[x] += pot[p];                                   // pot[p] is now relative to the root
        parent[x] = root;
        return root;
    }
    // Adds "height(b) - height(a) = d". Returns false if it contradicts the known facts.
    bool addFact(int a, int b, long long d) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return pot[b] - pot[a] == d;
        // height(b) = height(rb) + pot[b], height(a) = height(ra) + pot[a]
        // so height(rb) - height(ra) = d + pot[a] - pot[b]
        long long gap = d + pot[a] - pot[b];
        if (size[ra] < size[rb]) {                          // hang ra under rb: pot[ra] = height(ra) - height(rb) = -gap
            parent[ra] = rb;
            pot[ra] = -gap;
            size[rb] += size[ra];
        } else {                                            // hang rb under ra: pot[rb] = height(rb) - height(ra) = gap
            parent[rb] = ra;
            pot[rb] = gap;
            size[ra] += size[rb];
        }
        return true;
    }
    // Returns true and sets d = height(b) - height(a) when a and b are linked by known facts.
    bool query(int a, int b, long long& d) {
        if (find(a) != find(b)) return false;
        d = pot[b] - pot[a];
        return true;
    }
};
// [endregion]

int main() {
    int n, q;
    std::cin >> n >> q;
    WeightedDSU dsu(n);
    while (q--) {
        int type, a, b;
        std::cin >> type >> a >> b;
        if (type == 1) {
            long long d;
            std::cin >> d;
            std::cout << (dsu.addFact(a, b, d) ? "YES" : "NO") << "\n";
        } else {
            long long d;
            if (dsu.query(a, b, d)) std::cout << d << "\n";
            else std::cout << "?\n";
        }
    }
}
