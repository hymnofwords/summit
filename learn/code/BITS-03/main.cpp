#include <iostream>
#include "bits.hpp"
int main(){
 int n,k;Word target;std::cin>>n>>k>>target;std::vector<Word>a(n);for(auto&x:a)std::cin>>x;
 std::cout<<largest_mask(a,k,8)<<' '<<count_ranges(a,target,true)<<' '<<count_ranges(a,target,false)<<' '<<pair_xor_sum(a,8)<<' '<<count_xor_pairs(a,target)<<'\n';
 std::vector<int>w(a.begin(),a.end());auto bits=reachable(w,200);
 for(int i=0;i<=200;++i){std::cout<<((bits[i/64]>>(i%64))&1);}std::cout<<'\n';
 std::vector<std::vector<Word>>rows;for(Word x:a)rows.push_back({x});
 std::cout<<rectangles(rows)<<' '<<hamming(rows.front(),rows.back())<<'\n';
}