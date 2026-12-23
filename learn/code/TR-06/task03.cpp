#include <iostream>
#include "merging.hpp"
int main(){
    int n,k;std::cin>>n>>k;std::vector<std::vector<int>>g(n);
    for(int u=1;u<n;++u){int p;std::cin>>p;g[p].push_back(u);g[u].push_back(p);}
    Tree t(g);
    std::vector<I64>w(n);for(auto&x:w)std::cin>>x;
    std::cout<<all_sizes_knapsack(t,g,w,k)<<'\n';
}