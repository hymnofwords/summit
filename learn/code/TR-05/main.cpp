#include <iostream>
#include "tree_dp.hpp"
int main(){
    int n,k,c;std::cin>>n>>k>>c;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    std::vector<I64>w(n);for(auto&x:w)std::cin>>x;
    std::vector<int>mask(n);for(auto&x:mask)std::cin>>x;
    Rooted t(g);Directions d(g,t);auto sums=distance_sums(g,t);
    for(int u=0;u<n;++u)std::cout<<d.eccentricity(u)<<' '<<sums[u]<<' '<<best_through(d,u)<<'\n';
    std::cout<<connected_k(g,t,w,k)<<' '<<count_colours(g,t,mask,c)<<' '<<independent(g,t,w)<<'\n';
}