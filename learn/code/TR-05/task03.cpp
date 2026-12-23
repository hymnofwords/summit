#include <iostream>
#include "tree_dp.hpp"
int main(){
    int n,k;std::cin>>n>>k;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    Rooted t(g);
    std::vector<I64>w(n);for(auto&x:w)std::cin>>x;
    std::cout<<connected_k(g,t,w,k)<<'\n';
}