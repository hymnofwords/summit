#include <iostream>
#include "advanced.hpp"
int main(){
    int n;I64 mod;std::cin>>n>>mod;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    HLD t(g);auto a=connected_containing(g,t,mod);
    for(int u=0;u<n;++u)std::cout<<(u?" ":"")<<a[u];
    std::cout<<'\n';
}