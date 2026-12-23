#define SUMMIT_TEST
#include "Factory.cpp"
#include <cassert>
#include <random>
int main() {
    assert(earliest({3,5},4) == 9);
    assert(earliest({2,2},3) == 4);
    assert(earliest({7},0) == 0);
    assert(earliest({1000000000LL},1000000000LL) == 1000000000000000000LL);
    assert(earliest(std::vector<i64>(200000,1),1000000000LL)==5000);
    std::mt19937 gen(6842);
    for (int test=0; test<10000; ++test) {
        std::vector<i64> p(1+gen()%8);
        for(auto &x:p) x=1+gen()%14;
        const i64 goal=gen()%50;
        i64 t=0, made=0;
        while(made<goal) {
            ++t;
            for(i64 x:p) if(t%x==0) ++made;
        }
        assert(earliest(p,goal)==t);
    }
    std::cout << "PASS 5 boundary checks and 10000 differential tests\n";
}
