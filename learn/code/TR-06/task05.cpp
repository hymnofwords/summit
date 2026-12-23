#include <iostream>
#include "merging.hpp"
int main(){
    int n,q;std::cin>>n>>q;std::vector<std::vector<int>>g(n);
    for(int u=1;u<n;++u){int p;std::cin>>p;g[p].push_back(u);g[u].push_back(p);}
    Tree t(g);
    Queries ask(n);for(int i=0;i<q;++i){int u;I64 d;std::cin>>u>>d;ask[u].push_back({d,i});}
    for(int x:depth_queries(t,ask,q))std::cout<<x<<'\n';
}