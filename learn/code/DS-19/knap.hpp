#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>

struct Item { int weight; std::int64_t value; };

// A segment tree over question numbers. Each item sits on the nodes that cover its lifetime.
struct TimeKnapsack {
    int capacity, questions;
    std::vector<std::vector<Item>> node;
    std::vector<int> want;                           // capacity asked by each question
    std::vector<std::int64_t> answer;

    TimeKnapsack(int cap, std::vector<int> asked)
        : capacity(cap), questions(int(asked.size())), node(4 * asked.size() + 4), want(std::move(asked)), answer(want.size()) {}

    void add(int from, int to, Item item) {          // alive for questions from..to
        if (from <= to) add(1, 0, questions - 1, from, to, item);
    }
    void add(int k, int lo, int hi, int l, int r, Item item) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) { node[k].push_back(item); return; }
        const int mid = (lo + hi) / 2;
        add(2 * k, lo, mid, l, r, item);
        add(2 * k + 1, mid + 1, hi, l, r, item);
    }

    // [region walk]
    void walk(int k, int lo, int hi, std::vector<std::int64_t> best) {   // by value: a private copy
        for (const Item& it : node[k])
            for (int c = capacity; c >= it.weight; --c)                  // downwards: each item once
                best[c] = std::max(best[c], best[c - it.weight] + it.value);
        if (lo == hi) { answer[std::size_t(lo)] = best[std::size_t(want[std::size_t(lo)])]; return; }
        const int mid = (lo + hi) / 2;
        walk(2 * k, lo, mid, best);
        walk(2 * k + 1, mid + 1, hi, std::move(best));
    }
    // [endregion]
    void solve() {
        if (questions) walk(1, 0, questions - 1, std::vector<std::int64_t>(std::size_t(capacity) + 1, 0));
    }
};
