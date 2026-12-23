#include <iostream>
#include <string>

int main() {
    int letters, queries;
    std::cin >> letters >> queries;
    while (queries--) {
        int n;
        std::cin >> n;
        long long total = 1, good = 0;
        for (int i = 0; i < n; ++i) total *= letters;
        for (long long code = 0; code < total; ++code) {
            std::string w;
            long long rest = code;
            for (int i = 0; i < n; ++i) { w += static_cast<char>('a' + rest % letters); rest /= letters; }
            bool repeats = false;
            for (int block = 1; block < n && !repeats; ++block) {
                if (n % block != 0) continue;
                std::string built;
                for (int c = 0; c < n / block; ++c) built += w.substr(0, block);
                repeats = built == w;
            }
            if (!repeats) ++good;
        }
        std::cout << good % 998244353 << '\n';
    }
}
