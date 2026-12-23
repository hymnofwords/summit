#include <bits/stdc++.h>
using namespace std;

struct Item {                                   // counts every time an element is copied or moved
    static inline long long moves = 0;
    int x = 0;
    Item() = default;
    Item(int v) : x(v) {}
    Item(const Item& o) : x(o.x) { ++moves; }
    Item(Item&& o) noexcept : x(o.x) { ++moves; }
    Item& operator=(const Item& o) { x = o.x; ++moves; return *this; }
    Item& operator=(Item&& o) noexcept { x = o.x; ++moves; return *this; }
};

int main() {
    cout << "| n | buffer moves, push_back | moves, insert at the front | moves, erase at the front |\n|---:|---:|---:|---:|\n";
    for (int n : {10, 100, 1000, 10000}) {
        vector<Item> a;
        Item::moves = 0;
        for (int i = 0; i < n; ++i) a.push_back(Item(i));
        long long pushMoves = Item::moves - n;  // each push_back moves its own new element once; the rest is growth
        vector<Item> b;
        b.reserve(n);
        Item::moves = 0;
        for (int i = 0; i < n; ++i) b.insert(b.begin(), Item(i));
        long long insMoves = Item::moves - n;
        Item::moves = 0;
        while (!b.empty()) b.erase(b.begin());
        long long eraseMoves = Item::moves;
        cout << "| " << n << " | " << pushMoves << " | " << insMoves << " | " << eraseMoves << " |\n";
    }
}
