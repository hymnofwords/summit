#include <bits/stdc++.h>
using namespace std;
// [region snippet]
struct Item { long long w, v; };
struct Knapsack {
    vector<Item> items;          // sorted by value per unit of weight, best first
    long long cap, best = 0;
    // an optimistic value: fill the room greedily and allow one fraction of an item
    double bound(int i, long long room, long long value) const {
        double total = value;
        for (; i < (int)items.size() && items[i].w <= room; ++i)
            room -= items[i].w, total += items[i].v;
        if (i < (int)items.size()) total += double(items[i].v) * room / items[i].w;
        return total;
    }
    void search(int i, long long room, long long value) {
        best = max(best, value);
        if (i == (int)items.size() || bound(i, room, value) <= best) return;   // cut
        if (items[i].w <= room) search(i + 1, room - items[i].w, value + items[i].v);
        search(i + 1, room, value);
    }
    long long solve(vector<Item> input, long long capacity) {
        items = input;
        sort(items.begin(), items.end(), [](const Item& a, const Item& b) { return a.v * b.w > b.v * a.w; });
        cap = capacity;
        best = 0;
        search(0, cap, 0);
        return best;
    }
};
// [endregion]
int main() {
    int n;
    long long cap;
    cin >> n >> cap;
    vector<Item> items(n);
    for (auto& [w, v] : items) cin >> w >> v;
    Knapsack k;
    cout << k.solve(items, cap) << "\n";
}
