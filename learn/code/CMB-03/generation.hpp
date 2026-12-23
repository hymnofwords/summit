#pragma once
#include <algorithm>
#include <bit>
#include <numeric>
#include <vector>
#include <cstdint>
using U64=std::uint64_t;
// [region factorial]
std::vector<U64> factorials(int n) {
    std::vector<U64> f(n+1,1);
    for(int i=1;i<=n;++i) f[i]=f[i-1]*i;
    return f;
}
std::vector<int> unrank(int n,U64 rank) {
    auto f=factorials(n);
    std::vector<int> remaining(n),answer;
    std::iota(remaining.begin(),remaining.end(),1);
    for(int i=n;i>0;--i) {
        U64 digit=rank/f[i-1];
        rank%=f[i-1];
        answer.push_back(remaining[digit]);
        remaining.erase(remaining.begin()+digit);
    }
    return answer;
}
// [endregion]
// [region rank]
U64 rank_permutation(const std::vector<int>& p) {
    int n=static_cast<int>(p.size());
    auto f=factorials(n);
    std::vector<int> remaining(n);
    std::iota(remaining.begin(),remaining.end(),1);
    U64 rank=0;
    for(int i=0;i<n;++i) {
        auto it=std::find(remaining.begin(),remaining.end(),p[i]);
        rank+=static_cast<U64>(it-remaining.begin())*f[n-i-1];
        remaining.erase(it);
    }
    return rank;
}
// [endregion]
// [region successor]
bool next_combination(std::vector<int>& c,int n) {
    int k=static_cast<int>(c.size());
    for(int i=k-1;i>=0;--i) {
        if(c[i]<n-k+i+1) {
            ++c[i];
            for(int j=i+1;j<k;++j) c[j]=c[j-1]+1;
            return true;
        }
    }
    return false;
}
// [endregion]
// [region gray]
U64 gray(U64 i) { return i^(i>>1); }
U64 inverse_gray(U64 g) {
    U64 i=0;
    for(;g;g>>=1) i^=g;
    return i;
}
// [endregion]
