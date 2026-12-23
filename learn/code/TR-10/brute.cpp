#include <iostream>
#include <vector>
#include <algorithm>
using I64=long long;
int main(){
    int n,k,q;std::cin>>n>>k>>q;std::vector<int>p(n,-1);std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){std::cin>>p[v];g[p[v]].push_back(v);g[v].push_back(p[v]);}
    std::vector<I64>colour(n);for(auto&x:colour)std::cin>>x;
    std::vector<int>mark(k);for(int&x:mark)std::cin>>x;std::sort(mark.begin(),mark.end());mark.erase(std::unique(mark.begin(),mark.end()),mark.end());
    std::vector<std::vector<int>>d(n,std::vector<int>(n,-1));
    for(int u=0;u<n;++u){d[u][u]=0;std::vector<int>queue{u};for(std::size_t i=0;i<queue.size();++i){int x=queue[i];for(int y:g[x])if(d[u][y]<0){d[u][y]=d[u][x]+1;queue.push_back(y);}}}
    I64 sum=0,edges=0,diam=0;
    for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)if(colour[u]==colour[v])sum+=d[u][v];
    for(int u=1;u<n;++u){int cnt=0;for(int v:mark)cnt+=d[v][u]<d[v][p[u]];edges+=cnt>0&&cnt<static_cast<int>(mark.size());}
    for(int u:mark)for(int v:mark)diam=std::max(diam,static_cast<I64>(d[u][v]));
    std::cout<<sum<<' '<<2*edges-diam<<'\n';
    std::vector<bool>active(n);while(q--){int x;std::cin>>x;active[x]=!active[x];I64 ans=0;
        for(int u=0;u<n;++u)if(active[u])for(int v=u+1;v<n;++v)if(active[v])ans+=d[u][v];
        std::cout<<ans<<'\n';}
}