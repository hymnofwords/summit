#include <iostream>
#include "tree_dp.hpp"
int main(){
    int n,c;std::cin>>n>>c;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    Rooted t(g);
    std::vector<int>mask(n);for(auto&x:mask)std::cin>>x;
    std::cout<<count_colours(g,t,mask,c)<<'\n';
}