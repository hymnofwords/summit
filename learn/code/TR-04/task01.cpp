#include <iostream>
#include "tree.hpp"
int main(){
    int n,q;std::cin>>n>>q;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    std::vector<I64>a(n);for(auto&x:a)std::cin>>x;
    Tour t(g);auto f=flatten(t,a);std::vector<I64>pref(n+1);
    for(int i=0;i<n;++i)pref[i+1]=pref[i]+f[i];
    while(q--){int u,v;std::cin>>u>>v;std::cout<<t.ancestor(u,v)<<' '<<pref[t.tout[u]]-pref[t.tin[u]]<<'\n';}
}