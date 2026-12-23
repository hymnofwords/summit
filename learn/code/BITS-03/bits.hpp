#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <map>
#include <vector>
using Word=std::uint64_t;
// [region greedy]
Word largest_mask(const std::vector<Word>& a,int k,int width) {
    Word mask=0;
    for(int b=width-1;b>=0;--b) {
        Word trial=mask|(Word{1}<<b);
        int count=0;
        for(Word x:a)if((x&trial)==trial)++count;
        if(count>=k)mask=trial;
    }
    return mask;
}
// [endregion]
// [region ranges]
std::vector<std::pair<Word,Word>> extend(const std::vector<std::pair<Word,Word>>& previous,Word x,bool use_or) {
    std::vector<std::pair<Word,Word>> next{{x,1}};
    for(auto [value,count]:previous) {
        Word v=use_or?(value|x):(value&x);
        if(next.back().first==v)next.back().second+=count;
        else next.push_back({v,count});
    }
    return next;
}
Word count_ranges(const std::vector<Word>& a,Word target,bool use_or) {
    std::vector<std::pair<Word,Word>> state;
    Word ans=0;
    for(Word x:a) {
        state=extend(state,x,use_or);
        for(auto [v,c]:state)if(v==target)ans+=c;
    }
    return ans;
}
// [endregion]
// [region xor_pairs]
Word pair_xor_sum(const std::vector<Word>& a,int width) {
    Word total=0;
    for(int b=0;b<width;++b) {
        Word ones=0;
        for(Word x:a)ones+=(x>>b)&1;
        Word zeros=a.size()-ones;
        total+=ones*zeros*(Word{1}<<b);
    }
    return total;
}
Word count_xor_pairs(const std::vector<Word>& a,Word target) {
    std::map<Word,Word> seen;
    Word answer=0;
    for(Word x:a) {
        auto it=seen.find(x^target);
        if(it!=seen.end())answer+=it->second;
        ++seen[x];
    }
    return answer;
}
// [endregion]
// [region parallel]
int hamming(const std::vector<Word>& a,const std::vector<Word>& b) {
    int ans=0;
    for(std::size_t i=0;i<a.size();++i)ans+=std::popcount(a[i]^b[i]);
    return ans;
}
Word rectangles(const std::vector<std::vector<Word>>& rows) {
    Word answer=0;
    for(std::size_t i=0;i<rows.size();++i)
        for(std::size_t j=0;j<i;++j) {
            Word common=0;
            for(std::size_t w=0;w<rows[i].size();++w)
                common+=std::popcount(rows[i][w]&rows[j][w]);
            answer+=common*(common?common-1:0)/2;
        }
    return answer;
}
// [endregion]
// [region subset]
std::vector<Word> reachable(const std::vector<int>& weights,int limit) {
    std::vector<Word> bits(limit/64+1);bits[0]=1;
    for(int weight:weights) {
        if(weight>limit)continue;
        int blocks=weight/64,shift=weight%64;
        for(int j=static_cast<int>(bits.size())-1;j>=blocks;--j) {
            Word moved=bits[j-blocks]<<shift;
            if(shift && j>blocks)moved|=bits[j-blocks-1]>>(64-shift);
            bits[j]|=moved;
        }
        int used=limit%64+1;
        if(used<64)bits.back()&=(Word{1}<<used)-1;
    }
    return bits;
}
// [endregion]
