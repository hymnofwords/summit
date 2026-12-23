#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
#include <string>
using I64=long long;
int main(){
    int n,k,q;I64 mod;std::cin>>n>>k>>q>>mod;std::vector<int>p(n,-1);
    std::vector<std::vector<int>>g(n),h(n);
    for(auto*gr:{&g,&h})for(int v=1;v<n;++v){int a;std::cin>>a;if(gr==&g)p[v]=a;(*gr)[a].push_back(v);(*gr)[v].push_back(a);}
    std::vector<int>mark(k);for(int&u:mark)std::cin>>u;
    std::sort(mark.begin(),mark.end());mark.erase(std::unique(mark.begin(),mark.end()),mark.end());
    auto desc=[&](int u,int v){while(v!=-1&&v!=u)v=p[v];return v==u;};
    std::vector<std::vector<int>>d(n,std::vector<int>(n,-1));
    for(int s=0;s<n;++s){std::vector<int>queue{s};d[s][s]=0;for(std::size_t i=0;i<queue.size();++i){int u=queue[i];for(int v:g[u])if(d[s][v]<0){d[s][v]=d[s][u]+1;queue.push_back(v);}}}
    I64 e=0,sum=0;
    for(int v=1;v<n;++v){int count=0;for(int x:mark)count+=desc(v,x);e+=count>0&&count<static_cast<int>(mark.size());}
    for(std::size_t i=0;i<mark.size();++i)for(std::size_t j=i+1;j<mark.size();++j)sum+=d[mark[i]][mark[j]];
    auto canonical=[&](const std::vector<std::vector<int>>&a){
        std::function<std::string(int,int)>rec=[&](int u,int parent){std::vector<std::string>parts;for(int v:a[u])if(v!=parent)parts.push_back(rec(v,u));std::sort(parts.begin(),parts.end());std::string s="(";for(auto&x:parts)s+=x;return s+")";};
        std::string best=rec(0,-1);for(int u=1;u<n;++u)best=std::min(best,rec(u,-1));return best;};
    std::cout<<e<<' '<<sum<<' '<<(canonical(g)==canonical(h))<<'\n';
    std::vector<I64>cnt(n);for(int mask=1;mask<(1<<n);++mask){int count=0,edges=0;for(int u=0;u<n;++u)if(mask>>u&1){++count;if(u&&((mask>>p[u])&1))++edges;}if(edges==count-1)for(int u=0;u<n;++u)if(mask>>u&1)cnt[u]=(cnt[u]+1)%mod;}
    for(I64 x:cnt)std::cout<<x<<' ';
    std::cout<<'\n';
    int diam=0;for(const auto&r:d)diam=std::max(diam,*std::max_element(r.begin(),r.end()));std::cout<<diam<<'\n';
    for(const auto&r:d)std::cout<<*std::max_element(r.begin(),r.end())<<' ';
    std::cout<<'\n';
    std::vector<I64>a(n);std::vector<bool>marked(n);
    while(q--){int z,u,v;I64 x;std::cin>>z>>u;
        if(z<=3){std::cin>>v;if(z<=2)std::cin>>x;I64 s=0;for(int y=0;y<n;++y)if(d[u][y]+d[y][v]==d[u][v]){if(z==1)a[y]=x;else if(z==2)a[y]+=x;else s+=a[y];}if(z==3)std::cout<<s<<'\n';}
        else if(z==4)marked[u]=!marked[u];else{I64 s=0;for(int y=0;y<n;++y)if(marked[y])s+=d[u][y];std::cout<<s<<'\n';}}
}