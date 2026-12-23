#include <iostream>
#include "hld.hpp"
int main(){
    int n,q;std::cin>>n>>q;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    HLD t(g);
    while(q--){int u,v;std::cin>>u>>v;int pieces=0;
        t.path(u,v,[&](int,int){++pieces;});
        std::cout<<t.lca(u,v)<<' '<<pieces<<'\n';
    }
}