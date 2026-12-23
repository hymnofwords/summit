// Prints the table for two letters: listing and the half-length sum, side by side.
#include <iostream>
#include <string>

bool has_border(const std::string& word) {
    for (std::size_t b = 1; b < word.size(); ++b)
        if (word.compare(0, b, word, word.size() - b, b) == 0) return true;
    return false;
}

int main() {
    std::cout << "| length | all strings | with a border | unbordered | twice the line above | minus |\n";
    std::cout << "|---:|---:|---:|---:|---:|:---|\n";
    long long u[9] = {};
    for (int len = 1; len <= 8; ++len) {
        long long bordered = 0;
        for (int code = 0; code < (1 << len); ++code) {
            std::string word;
            for (int i = 0; i < len; ++i) word += (code >> i & 1) ? 'b' : 'a';
            if (has_border(word)) ++bordered;
        }
        u[len] = (1LL << len) - bordered;
        std::cout << "| " << len << " | " << (1LL << len) << " | " << bordered << " | " << u[len] << " | ";
        if (len == 1) std::cout << "start | - |\n";
        else if (len % 2 == 0) std::cout << 2 * u[len - 1] << " | u(" << len / 2 << ") = " << u[len / 2] << " |\n";
        else std::cout << 2 * u[len - 1] << " | nothing |\n";
    }
}
