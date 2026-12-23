#include <iostream>
#include "merging.hpp"
int main(){
    int n,q;std::cin>>n>>q;std::vector<std::vector<int>>g(n);
    for(int u=1;u<n;++u){int p;std::cin>>p;g[p].push_back(u);g[u].push_back(p);}
    Tree t(g);
    std::vector<I64>key(n);for(auto&x:key)std::cin>>x;
    Queries ask(n);for(int i=0;i<q;++i){int u;I64 x;std::cin>>u>>x;ask[u].push_back({x,i});}
    for(int x:merge_queries(t,key,ask,q))std::cout<<x<<'\n';
}