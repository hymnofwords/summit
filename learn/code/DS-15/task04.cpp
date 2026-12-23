#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>
struct Node {
    char ch = 0;
    int size = 0, left = 0, right = 0;
    unsigned pri = 0;
    bool flip = false, swap_case = false;
};
std::vector<Node> t(1);
std::mt19937 tickets(5);
char other_case(char c) { return static_cast<char>(c ^ 32); }  // letters only
void reverse_piece(int v) {
    if (v) t[v].flip ^= true;
}
void case_piece(int v) {
    if (v == 0) return;
    t[v].ch = other_case(t[v].ch);
    t[v].swap_case ^= true;  // still owed to the children
}
void push(int v) {
    if (t[v].flip) {
        std::swap(t[v].left, t[v].right);
        reverse_piece(t[v].left);
        reverse_piece(t[v].right);
        t[v].flip = false;
    }
    if (t[v].swap_case) {
        case_piece(t[v].left);
        case_piece(t[v].right);
        t[v].swap_case = false;
    }
}
void pull(int v) { t[v].size = 1 + t[t[v].left].size + t[t[v].right].size; }
std::pair<int, int> split(int v, int k) {
    if (v == 0) return {0, 0};
    push(v);
    int before = t[t[v].left].size;
    if (before < k) {
        auto [a, b] = split(t[v].right, k - before - 1);
        t[v].right = a;
        pull(v);
        return {v, b};
    }
    auto [a, b] = split(t[v].left, k);
    t[v].left = b;
    pull(v);
    return {a, v};
}
int merge(int a, int b) {
    if (a == 0) return b;
    if (b == 0) return a;
    if (t[a].pri < t[b].pri) {
        push(a);
        t[a].right = merge(t[a].right, b);
        pull(a);
        return a;
    }
    push(b);
    t[b].left = merge(a, t[b].left);
    pull(b);
    return b;
}
int build(const std::string& s) {
    int root = 0;
    for (char c : s) {
        t.push_back({c, 1, 0, 0, static_cast<unsigned>(tickets()), false, false});
        root = merge(root, static_cast<int>(t.size()) - 1);
    }
    return root;
}
void print(int v) {
    if (v == 0) return;
    push(v);
    print(t[v].left);
    std::cout << t[v].ch;
    print(t[v].right);
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string start;
    int q;
    std::cin >> start >> q;
    int root = build(start);
    while (q--) {
        char c;
        int p;
        std::cin >> c >> p;
        if (c == 'I') {
            std::string word;
            std::cin >> word;
            auto [a, b] = split(root, p);
            root = merge(merge(a, build(word)), b);
            continue;
        }
        int len;
        std::cin >> len;
        auto [a, rest] = split(root, p);
        auto [m, b] = split(rest, len);
        if (c == 'R') reverse_piece(m);
        else if (c == 'F') case_piece(m);
        else if (c == 'P') {
            print(m);
            std::cout << '\n';
        } else m = 0;  // D
        root = merge(merge(a, m), b);
    }
}
