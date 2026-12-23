#include <iostream>
#include "advanced.hpp"
int main(){
    int n,k;std::cin>>n>>k;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    std::vector<int>mark(k);for(int&u:mark)std::cin>>u;
    HLD t(g);auto [edges,sum]=virtual_stats(t,mark);
    std::cout<<edges<<' '<<sum<<'\n';
}