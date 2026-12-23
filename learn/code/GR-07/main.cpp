#include "components.hpp"
#include <iostream>
int main(){
    int n,m;std::cin>>n>>m;Graph g(n);for(int i=0,u,v;i<m;++i){std::cin>>u>>v;g[u].push_back(v);}
    std::vector<I64>w(n);for(auto &x:w)std::cin>>x;
    std::vector<int>next(n);for(int &x:next)std::cin>>x;
    auto a=kosaraju(g),b=tarjan(g);auto f=describe(next);Jumps j(next);
    for(int u=0;u<n;++u)for(int v=0;v<n;++v)std::cout<<(a.id[u]==a.id[v])<<(b.id[u]==b.id[v])<<' ';
    auto [s,t]=missing_route(g);std::cout<<(s==-1)<<' ';
    std::cout<<max_collect(g,w)<<' ';
    for(int u=0;u<n;++u){
        auto x=floyd([&](int v){return next[v];},u),y=brent([&](int v){return next[v];},u);
        std::cout<<f.depth[u]<<' '<<f.length[u]<<' '<<x.first<<' '<<x.second<<' '<<y.first<<' '<<y.second<<' ';
        for(int v=0;v<n;++v)std::cout<<distance_to(f,j,u,v)<<' ';
    }
    std::cout<<'\n';
}
