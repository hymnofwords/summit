#pragma once
#include <vector>

// [region tree]
// Card needs a default value that changes nothing and a static merge(left, right).
template <class Card>
struct CardTree {
    int size = 1;              // number of leaves, a power of two
    std::vector<Card> node;    // node[1] is the root; the leaves start at node[size]

    explicit CardTree(const std::vector<Card>& leaves) {
        while (size < static_cast<int>(leaves.size())) size *= 2;
        node.assign(2 * size, Card{});
        for (std::size_t i = 0; i < leaves.size(); ++i) node[size + i] = leaves[i];
        for (int k = size - 1; k >= 1; --k) node[k] = Card::merge(node[2 * k], node[2 * k + 1]);
    }
    void set(int i, const Card& card) {
        int k = size + i;
        node[k] = card;
        for (k /= 2; k >= 1; k /= 2) node[k] = Card::merge(node[2 * k], node[2 * k + 1]);
    }
    Card get(int l, int r) const {   // inclusive [l, r]
        Card left{}, right{};        // pieces gathered from each end, kept in order
        for (int a = size + l, b = size + r + 1; a < b; a /= 2, b /= 2) {
            if (a % 2 == 1) left = Card::merge(left, node[a++]);
            if (b % 2 == 1) right = Card::merge(node[--b], right);
        }
        return Card::merge(left, right);
    }
};
// [endregion]
