#include <iostream>
#include "grundy.hpp"
int main(){
    int n,m;std::cin>>n>>m;std::vector<std::vector<int>>g(n);
    while(m--){int u,v;std::cin>>u>>v;g[u].push_back(v);}
    auto a=*grundy_dag(g);
    for(int i=0;i<n;++i)std::cout<<(i?" ":"")<<a[i];
    std::cout<<'\n';
}