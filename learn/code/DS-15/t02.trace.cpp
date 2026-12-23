#include <cstdio>
#include <string>
#include <vector>
#include "seq.hpp"
static std::string show(Sequence& s, int v) {
    std::vector<long long> out;
    s.collect(v, out);
    std::string r;
    for (auto x : out) r += (r.empty() ? "" : " ") + std::to_string(x);
    return r.empty() ? "(empty)" : r;
}
int main() {
    Sequence s;
    const long long a[] = {5, 8, 2, 9, 4, 7};
    const unsigned p[] = {50, 20, 60, 10, 40, 30};
    for (int i = 0; i < 6; ++i) {
        int v = s.make(a[i]);
        s.t[v].pri = p[i];
        s.root = s.merge(s.root, v);
    }
    std::printf("**Counting down to position 3** (find the 5th item).\n\n| Node value | Left side holds | Positions still to skip | Move |\n|---:|---:|---:|---|\n");
    for (int v = s.root, k = 4;;) {
        int before = s.t[s.t[v].left].size;
        const char* move = k < before ? "go left" : k == before ? "stop: this is it" : "skip left side and this node, go right";
        std::printf("| %lld | %d | %d | %s |\n", s.t[v].val, before, k, move);
        if (k == before) break;
        if (k < before) v = s.t[v].left;
        else {
            k -= before + 1;
            v = s.t[v].right;
        }
    }
    std::printf("\n**Reverse positions 1 to 4.**\n\n| Step | Sequence or pieces | Sum of the piece |\n|---|---|---:|\n");
    std::printf("| start | %s | %lld |\n", show(s, s.root).c_str(), s.t[s.root].sum);
    auto [x, rest] = s.split(s.root, 1);
    auto [mid, y] = s.split(rest, 4);
    std::printf("| split off the first 1 | %s | %lld |\n", show(s, x).c_str(), s.t[x].sum);
    std::printf("| split off the next 4 | %s | %lld |\n", show(s, mid).c_str(), s.t[mid].sum);
    std::printf("| what is left | %s | %lld |\n", show(s, y).c_str(), s.t[y].sum);
    s.t[mid].flip = !s.t[mid].flip;
    std::printf("| flag the middle root (value %lld), then read it | %s | %lld |\n", s.t[mid].val, show(s, mid).c_str(), s.t[mid].sum);
    s.root = s.merge(s.merge(x, mid), y);
    std::printf("| merge all three | %s | %lld |\n", show(s, s.root).c_str(), s.t[s.root].sum);
}
