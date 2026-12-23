#include <iostream>
#include <vector>
#include <queue>
#include <functional>
#include <algorithm>
using I64=long long;
int main(){
    int n,k,lo,hi,q;std::cin>>n>>k>>lo>>hi>>q;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[v].push_back(p);g[p].push_back(v);}
    std::vector<bool>blocked(n);std::vector<int>cp(n,-1);
    auto comp=[&](int s,int exclude){
        std::vector<int>v;std::vector<bool>seen(n);seen[s]=true;v.push_back(s);
        for(std::size_t i=0;i<v.size();++i)for(int u:g[v[i]])if(!blocked[u]&&u!=exclude&&!seen[u]){seen[u]=true;v.push_back(u);}
        return v;};
    std::function<void(int,int)>build=[&](int s,int p){
        auto v=comp(s,-1);int m=static_cast<int>(v.size()),c=n;
        for(int u:v){int largest=0;for(int x:g[u])if(!blocked[x])largest=std::max(largest,static_cast<int>(comp(x,u).size()));
            if(largest<=m/2)c=std::min(c,u);}
        cp[c]=p;blocked[c]=true;for(int x:g[c])if(!blocked[x])build(x,c);
    };
    build(0,-1);for(int p:cp)std::cout<<p<<' ';std::cout<<'\n';
    std::vector<std::vector<int>>d(n,std::vector<int>(n,-1));
    for(int s=0;s<n;++s){std::queue<int>queue;queue.push(s);d[s][s]=0;while(!queue.empty()){int u=queue.front();queue.pop();for(int v:g[u])if(d[s][v]<0){d[s][v]=d[s][u]+1;queue.push(v);}}}
    I64 exact=0,range=0;
    for(int u=0;u<n;++u)for(int v=u+1;v<n;++v){exact+=d[u][v]==k;range+=lo<=d[u][v]&&d[u][v]<=hi;}
    std::cout<<exact<<' '<<range<<'\n';
    std::vector<bool>marked(n),ever(n);
    while(q--){int z,u;std::cin>>z>>u;if(z==1){marked[u]=!marked[u];ever[u]=true;}else{
        int a=n,b=n;for(int v=0;v<n;++v){if(marked[v])a=std::min(a,d[u][v]);if(ever[v])b=std::min(b,d[u][v]);}
        std::cout<<(a==n?-1:a)<<' '<<(b==n?-1:b)<<'\n';}}
}