#include <iostream>
#include <vector>
#include <functional>
#include <queue>
#include <limits>
#include <algorithm>
#include <tuple>
using I64=long long;
int main(){
    int n,m,dir,k,len;std::cin>>n>>m>>dir>>k>>len;
    std::vector<std::tuple<int,int,I64>>edges(m);for(auto&[u,v,w]:edges)std::cin>>u>>v>>w;
    int all=(1<<m)-1;
    std::vector<std::vector<int>>memo(1<<m,std::vector<int>(n,-1));
    std::function<bool(int,int)>trail=[&](int u,int mask){if(mask==all)return true;int&ans=memo[mask][u];if(ans!=-1)return ans!=0;
        for(int i=0;i<m;++i)if(!(mask>>i&1)){auto[a,b,w]=edges[i];(void)w;if(a==u&&trail(b,mask|(1<<i)))return (ans=1)!=0;if(!dir&&b==u&&trail(a,mask|(1<<i)))return (ans=1)!=0;}
        return (ans=0)!=0;};
    bool ok=false;for(int u=0;u<n;++u)ok|=trail(u,0);
    std::cout<<ok<<" 1\n";
    std::vector<std::vector<bool>>adj(n,std::vector<bool>(n));
    for(auto [u,v,w]:edges){(void)w;adj[u][v]=true;if(!dir)adj[v][u]=true;}
    std::vector<int>order(n);for(int u=0;u<n;++u)order[u]=u;
    bool ham=false;do{bool good=true;for(int i=1;i<n;++i)good&=adj[order[i-1]][order[i]];if(good){ham=true;break;}}while(std::next_permutation(order.begin(),order.end()));
    std::cout<<ham<<" 1\n1\n";
    constexpr I64 INF=std::numeric_limits<I64>::max()/4;
    int start=m?std::get<0>(edges[0]):0;std::vector<std::vector<I64>>d(1<<m,std::vector<I64>(n,INF));
    using Item=std::tuple<I64,int,int>;std::priority_queue<Item,std::vector<Item>,std::greater<Item>>heap;d[0][start]=0;heap.push({0,0,start});
    while(!heap.empty()){
        auto [dist,mask,u]=heap.top();heap.pop();if(dist!=d[mask][u])continue;
        for(int i=0;i<m;++i){auto[a,b,w]=edges[i];if(a!=u&&b!=u)continue;int v=a==u?b:a,next=mask|(1<<i);if(dist+w<d[next][v]){d[next][v]=dist+w;heap.push({dist+w,next,v});}}
    }
    std::cout<<(d[all][start]==INF?-1:d[all][start])<<'\n';
}