#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <limits>
using I64=long long;
int main(){
    int n,k,q;I64 dist;std::cin>>n>>k>>dist>>q;std::vector<int>p(n,-1),depth(n);
    for(int u=1;u<n;++u){std::cin>>p[u];depth[u]=depth[p[u]]+1;}
    std::vector<I64>w(n);std::vector<int>co(n);for(auto&x:w)std::cin>>x;for(auto&x:co)std::cin>>x;
    auto desc=[&](int u,int v){while(v!=-1&&v!=u)v=p[v];return v==u;};
    while(q--){int u,c,d;std::cin>>u>>c>>d;int a=0,b=0;for(int v=0;v<n;++v)if(desc(u,v)){a+=co[v]==c;b+=depth[v]-depth[u]==d;}std::cout<<a<<' '<<b<<'\n';}
    for(int u=0;u<n;++u){std::set<int>s;for(int v=0;v<n;++v)if(desc(u,v))s.insert(co[v]);std::cout<<s.size()<<' ';}
    I64 best=std::numeric_limits<I64>::lowest(),pairs=0;
    for(int bits=1;bits<(1<<n);++bits){I64 total=0;int count=0,edges=0;for(int u=0;u<n;++u)if(bits>>u&1){++count;total+=w[u];if(u&&((bits>>p[u])&1))++edges;}if(count==k&&edges==k-1)best=std::max(best,total);}
    for(int a=0;a<n;++a)for(int b=a+1;b<n;++b){int c=a;while(!desc(c,b))c=p[c];pairs+=(depth[a]+depth[b]-2*depth[c]==dist);}
    std::cout<<'\n'<<best<<' '<<pairs<<'\n';
}