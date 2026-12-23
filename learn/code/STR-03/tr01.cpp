#include <iostream>
#include <string>
#include "str3.hpp"
int main() {
    Trie t;
    std::cout << "| Word added | Nodes already there | New nodes | Total nodes |\n|---|---|---|---|\n";
    for (std::string w : {"an", "ant", "and", "bee"}) {
        int shared = 0, v = 0;
        for (char ch : w) {
            v = t.go[v][ch - 'a'];
            if (v == 0) break;
            ++shared;
        }
        std::size_t before = t.go.size();
        t.add(w);
        std::cout << "| " << w << " | " << shared << " | " << t.go.size() - before << " | " << t.go.size() << " |\n";
    }
    Trie d;
    for (std::string w : {"a", "ab", "b", "ba"}) d.add(w);
    const std::string text = "abab";
    const int n = static_cast<int>(text.size());
    std::vector<int> ways(n + 1, 0);
    ways[n] = 1;
    std::cout << "\n| Start i | Rest of the text | Words that fit at i | ways[i] |\n|---|---|---|---|\n";
    std::cout << "| 4 | (empty) | none needed | 1 |\n";
    for (int i = n - 1; i >= 0; --i) {
        std::string used;
        for (int v = 0, j = i; j < n; ++j) {
            v = d.go[v][text[j] - 'a'];
            if (v == 0) break;
            if (d.ends[v]) {
                ways[i] += ways[j + 1];
                if (!used.empty()) used += ", ";
                used += text.substr(i, j - i + 1) + " (+" + std::to_string(ways[j + 1]) + ")";
            }
        }
        std::cout << "| " << i << " | " << text.substr(i) << " | " << used << " | " << ways[i] << " |\n";
    }
}
