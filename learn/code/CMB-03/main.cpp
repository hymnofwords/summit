#include <iostream>
#include "generation.hpp"
int main(){
    int n,k; U64 r;std::cin>>n>>k>>r;
    auto p=unrank(n,r); for(int x:p)std::cout<<x<<' ';
    std::cout<<'\n'<<rank_permutation(p)<<'\n';
    std::vector<int> c(k);std::iota(c.begin(),c.end(),1);
    do{for(int x:c)std::cout<<x<<' ';std::cout<<'\n';}while(next_combination(c,n));
    for(U64 i=0;i<(U64{1}<<n);++i)std::cout<<gray(i)<<':'<<inverse_gray(gray(i))<<' ';
    std::cout<<'\n';
}