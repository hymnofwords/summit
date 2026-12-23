#include <iostream>
#include "str3.hpp"

int main() {
    Trie contacts;
    for (const char* word : {"an", "ant", "and", "bee"}) contacts.add(word);
    std::cout << contacts.contains("an") << contacts.contains("a") << contacts.contains("ant") << "\n";
    std::cout << contacts.count_prefix("an") << " " << contacts.count_prefix("b") << " " << contacts.count_prefix("c") << "\n";
    contacts.add("ant", -1);                       // remove one stored word
    std::cout << contacts.contains("ant") << " " << contacts.count_prefix("an") << "\n";
    std::cout << contacts.go.size() << " nodes\n";

    Trie stock;
    for (const char* word : {"a", "ab", "b", "ba"}) stock.add(word);
    std::cout << count_splits(stock, "abab") << " ways\n";
}
