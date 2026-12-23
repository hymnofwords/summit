#include "trace.hpp"
int main() {
    Treap s;
    const int k[] = {50, 30, 70, 20, 40, 60, 80};
    const unsigned p[] = {12, 25, 18, 60, 31, 44, 90};
    std::printf("**Inserting one key at a time.** Small ticket on top.\n\n| Key | Ticket | Shape afterwards |\n|---:|---:|---|\n");
    for (int i = 0; i < 7; ++i) {
        put(s, k[i], p[i]);
        std::printf("| %d | %u | %s |\n", k[i], p[i], shape(s, s.root).c_str());
    }
    std::printf("\n**Splitting at 65** (keys below 65 go to the first part).\n\n| Node visited | Is its key < 65? | It joins | With its | Continue into |\n|---:|---|---|---|---|\n");
    for (int v = s.root; v != 0;) {
        bool small = s.t[v].key < 65;
        int next = small ? s.t[v].right : s.t[v].left;
        std::printf("| %d | %s | the %s part | %s side | %s |\n", s.t[v].key, small ? "yes" : "no", small ? "first" : "second",
                    small ? "left" : "right", next ? std::to_string(s.t[next].key).c_str() : "nothing");
        v = next;
    }
    auto [a, b] = s.split(s.root, 65);
    std::printf("\nFirst part: %s, holding %s. Second part: %s, holding %s.\n", shape(s, a).c_str(), keys(s, a).c_str(),
                shape(s, b).c_str(), keys(s, b).c_str());
    std::printf("\n**Merging the two parts back.**\n\n| Root of first | Root of second | Smaller ticket | Goes on top |\n|---|---|---|---|\n");
    for (int x = a, y = b; x != 0 && y != 0;) {
        bool left = s.t[x].pri < s.t[y].pri;
        std::printf("| %d (ticket %u) | %d (ticket %u) | %u | %d |\n", s.t[x].key, s.t[x].pri, s.t[y].key, s.t[y].pri,
                    left ? s.t[x].pri : s.t[y].pri, left ? s.t[x].key : s.t[y].key);
        if (left) x = s.t[x].right;
        else y = s.t[y].left;
    }
    s.root = s.merge(a, b);
    std::printf("\nResult: %s, the same treap as before the split.\n", shape(s, s.root).c_str());
}
