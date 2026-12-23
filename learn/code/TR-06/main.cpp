#include <iostream>
#include "merging.hpp"
int main(){
    int n,k,q;I64 dist;std::cin>>n>>k>>dist>>q;std::vector<std::vector<int>>g(n);
    for(int u=1;u<n;++u){int p;std::cin>>p;g[p].push_back(u);g[u].push_back(p);}
    std::vector<I64>w(n),key(n);std::vector<int>co(n);for(auto&x:w)std::cin>>x;
    for(int u=0;u<n;++u){std::cin>>co[u];key[u]=co[u];}
    Queries qc(n),qd(n);for(int i=0;i<q;++i){int u;I64 c,d;std::cin>>u>>c>>d;qc[u].push_back({c,i});qd[u].push_back({d,i});}
    Tree t(g);auto a=merge_queries(t,key,qc,q),b=depth_queries(t,qd,q),s=sack_distinct(t,g,co,5);
    for(int i=0;i<q;++i)std::cout<<a[i]<<' '<<b[i]<<'\n';
    for(int x:s)std::cout<<x<<' ';
    std::cout<<'\n'<<all_sizes_knapsack(t,g,w,k)<<' '<<count_paths(t,g,dist)<<'\n';
}