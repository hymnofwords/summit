#include <iostream>
#include <string>
#include "cards.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    std::vector<Run> leaves;
    for (char ch : s) leaves.push_back(Run::seat(ch == '1'));
    CardTree<Run> tree(leaves);
    while (q--) {
        int type, l;
        std::cin >> type >> l;
        if (type == 1) {
            s[l] = s[l] == '1' ? '0' : '1';
            tree.set(l, Run::seat(s[l] == '1'));
            continue;
        }
        int r, k;
        std::cin >> r >> k;
        // tiles of [l, r] from left to right
        std::vector<int> left, right;
        for (int a = tree.size + l, b = tree.size + r + 1; a < b; a /= 2, b /= 2) {
            if (a % 2 == 1) left.push_back(a++);
            if (b % 2 == 1) right.push_back(--b);
        }
        left.insert(left.end(), right.rbegin(), right.rend());
        Run seen;   // the tiles already passed
        int answer = -1;
        for (int node : left) {
            const Run& card = tree.node[node];
            int width = 1, first = node;
            while (first < tree.size) { first *= 2; width *= 2; }
            int lo = first - tree.size;
            if (seen.suf + card.pre >= k) { answer = lo - seen.suf; break; }
            if (card.best >= k) {
                while (width > 1) {
                    const Run& x = tree.node[2 * node];
                    const Run& y = tree.node[2 * node + 1];
                    width /= 2;
                    if (x.best >= k) node = 2 * node;
                    else if (x.suf + y.pre >= k) { lo += width - x.suf; break; }
                    else { node = 2 * node + 1; lo += width; }
                }
                answer = lo;
                break;
            }
            seen = Run::merge(seen, card);
        }
        std::cout << answer << '\n';
    }
}
