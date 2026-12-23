#include <atcoder/scc>
#include <vector>
#include <algorithm>
#include <iostream>
// [region acl_dp]
int main(){
    int n,m;std::cin>>n>>m;
    std::vector<long long>w(n);for(auto &x:w)std::cin>>x;
    atcoder::scc_graph g(n);
    std::vector<std::pair<int,int>>e(m);
    for(auto &[u,v]:e){std::cin>>u>>v;g.add_edge(u,v);}
    auto groups=g.scc();
    int k=(int)groups.size();
    std::vector<int>id(n);
    std::vector<long long>sum(k);
    for(int c=0;c<k;++c)for(int u:groups[c]){id[u]=c;sum[c]+=w[u];}
    std::vector<std::vector<int>>dag(k);
    for(auto [u,v]:e)if(id[u]!=id[v])dag[id[u]].push_back(id[v]);
    auto dp=sum;
    for(int c=k-1;c>=0;--c)
        for(int v:dag[c])dp[c]=std::max(dp[c],sum[c]+dp[v]);
    std::cout<<(k?*std::max_element(dp.begin(),dp.end()):0)<<'\n';
}
// [endregion]
