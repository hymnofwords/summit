#include <iostream>
#include "hld.hpp"
int main(){
    int n,q;std::cin>>n>>q;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    std::vector<I64>a(n);for(auto&x:a)std::cin>>x;
    HLD t(g);TreeRanges r(t,a);
    while(q--){int z,u,v;I64 d;std::cin>>z>>u;
        if(z==1){std::cin>>v>>d;r.path_add(u,v,d);}
        else if(z==2){std::cin>>v;std::cout<<r.path_sum(u,v)<<'\n';}
        else if(z==3){std::cin>>d;r.subtree_add(u,d);}
        else if(z==4)std::cout<<r.subtree_sum(u)<<'\n';
        else if(z==5){std::cin>>v;std::cout<<t.lca(u,v)<<'\n';}
        else if(z==6){std::cin>>v;std::cout<<r.path_sum(u,v,true)<<'\n';}
        else{std::cin>>v>>d;r.path_add(u,v,d,true);}
    }
}