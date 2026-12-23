#include <iostream>
#include "advanced.hpp"
int main(){
    int n,q;std::cin>>n>>q;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    HLD t(g);AdvancedPath a(t);
    while(q--){int z,u,v;std::cin>>z>>u>>v;
        if(z==3)std::cout<<a.query(u,v)<<'\n';
        else{I64 x;std::cin>>x;a.update(u,v,z==1?Tag{true,x,0}:Tag{false,0,x});}
    }
}