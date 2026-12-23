#pragma once
#include <algorithm>
#include <vector>
#include <cstdint>
#include <utility>
using I64=long long;
using U64=std::uint64_t;
// [region sums]
std::vector<I64> sums(const std::vector<I64>& a,int l,int r) {
    std::vector<I64> s{0};
    s.reserve(std::size_t{1}<<(r-l));
    for(int i=l;i<r;++i) {
        std::size_t old=s.size();
        for(std::size_t j=0;j<old;++j)s.push_back(s[j]+a[i]);
    }
    return s;
}
bool subset_exists(const std::vector<I64>& a,I64 target) {
    int n=static_cast<int>(a.size()),mid=n/2;
    auto left=sums(a,0,mid),right=sums(a,mid,n);
    std::sort(right.begin(),right.end());
    for(I64 x:left)if(std::binary_search(right.begin(),right.end(),target-x))return true;
    return false;
}
// [endregion]
// [region count]
U64 subset_count(const std::vector<I64>& a,I64 target) {
    int n=static_cast<int>(a.size()),mid=n/2;
    auto left=sums(a,0,mid),right=sums(a,mid,n);
    std::sort(right.begin(),right.end());
    U64 count=0;
    for(I64 x:left) {
        auto [lo,hi]=std::equal_range(right.begin(),right.end(),target-x);
        count+=static_cast<U64>(hi-lo);
    }
    return count;
}
// [endregion]
// [region interval]
U64 subset_between(const std::vector<I64>& a,I64 lo,I64 hi) {
    int n=static_cast<int>(a.size()),mid=n/2;
    auto left=sums(a,0,mid),right=sums(a,mid,n);
    std::sort(right.begin(),right.end());
    U64 count=0;
    for(I64 x:left)count+=static_cast<U64>(std::upper_bound(right.begin(),right.end(),hi-x)-std::lower_bound(right.begin(),right.end(),lo-x));
    return count;
}
// [endregion]
// [region four]
U64 four_lists(const std::vector<I64>& a,const std::vector<I64>& b,const std::vector<I64>& c,const std::vector<I64>& d,I64 target) {
    std::vector<I64> right;
    right.reserve(c.size()*d.size());
    for(I64 x:c)for(I64 y:d)right.push_back(x+y);
    std::sort(right.begin(),right.end());
    U64 count=0;
    for(I64 x:a)for(I64 y:b) {
        auto [lo,hi]=std::equal_range(right.begin(),right.end(),target-x-y);
        count+=static_cast<U64>(hi-lo);
    }
    return count;
}
// [endregion]
