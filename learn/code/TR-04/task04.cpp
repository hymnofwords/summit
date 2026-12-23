#include <iostream>
#include "tree.hpp"
int main(){
    int n;std::cin>>n;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    std::vector<I64>a(n);for(auto&x:a)std::cin>>x;
    Tour t(g);auto d=distinct_colours(t,a);
    for(int u=0;u<n;++u)std::cout<<(u?" ":"")<<d[u];
    std::cout<<'\n';
}