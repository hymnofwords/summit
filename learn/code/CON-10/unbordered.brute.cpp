// Writes out every string and tries every border length. Only for tiny sizes.
#include <iostream>
#include <string>

// [region brute]
bool has_border(const std::string& word) {
    const std::size_t len = word.size();
    for (std::size_t b = 1; b < len; ++b)
        if (word.compare(0, b, word, len - b, b) == 0) return true;   // prefix of length b == suffix
    return false;
}

long long count_by_listing(int letters, int len) {
    long long total = 1;
    for (int i = 0; i < len; ++i) total *= letters;
    long long good = 0;
    for (long long code = 0; code < total; ++code) {                  // code written in base `letters`
        std::string word;
        long long rest = code;
        for (int i = 0; i < len; ++i) {
            word += static_cast<char>('a' + rest % letters);
            rest /= letters;
        }
        if (!has_border(word)) ++good;
    }
    return good;
}
// [endregion]

int main() {
    int letters, longest;
    std::cin >> letters >> longest;
    for (int len = 1; len <= longest; ++len)
        std::cout << count_by_listing(letters, len) << (len == longest ? '\n' : ' ');
}
