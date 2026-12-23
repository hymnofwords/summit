#include <atcoder/scc>
#include <iostream>
#include <vector>
// [region acl]
int main(){
    int n,m;std::cin>>n>>m;
    atcoder::scc_graph g(n);
    std::vector<std::pair<int,int>>edges(m);
    for(auto &[u,v]:edges){
        std::cin>>u>>v;
        g.add_edge(u,v);
    }
    auto groups=g.scc();
    std::vector<int>id(n);
    for(int c=0;c<(int)groups.size();++c)
        for(int u:groups[c])id[u]=c;
    std::cout<<groups.size()<<'\n';
    for(int u=0;u<n;++u)std::cout<<id[u]<<' ';
    std::cout<<'\n';
}
// [endregion]
