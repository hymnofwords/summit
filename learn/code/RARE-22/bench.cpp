// Times the two ways of answering one k. Built only; run by hand (see work/RARE-22/demos).
#include <chrono>
#include <iostream>
#include <random>
#include "residue.hpp"
int main() {
    const int n = 1'000'000, rounds = 400;
    Residues words(n, 64), walk(n, 1);           // walk: every k counts as large
    std::mt19937 rng(1);
    for (int x = 0; x < n; ++x)
        if (rng() & 1) words.toggle(x), walk.toggle(x);
    long long sink = 0;
    for (int k : {4, 8, 16, 32, 63}) {
        for (const Residues* s : {&words, &walk}) {
            auto start = std::chrono::steady_clock::now();
            for (int i = 0; i < rounds; ++i) sink += s->count(k, i % k);
            std::chrono::duration<double, std::micro> used = std::chrono::steady_clock::now() - start;
            std::cout << "k=" << k << (s == &words ? " words " : " walk  ") << used.count() / rounds << " us\n";
        }
    }
    std::cout << (sink > 0) << '\n';
}
