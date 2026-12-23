#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <functional>
#include <limits>
using I64=long long;
int main(){
    int n,k,c;std::cin>>n>>k>>c;std::vector<int>p(n,-1);std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){std::cin>>p[v];g[p[v]].push_back(v);g[v].push_back(p[v]);}
    std::vector<I64>w(n);for(auto&x:w)std::cin>>x;
    std::vector<int>mask(n);for(auto&x:mask)std::cin>>x;
    std::vector<std::vector<int>>d(n,std::vector<int>(n,-1));
    for(int s=0;s<n;++s){std::queue<int>q;q.push(s);d[s][s]=0;while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(d[s][v]<0){d[s][v]=d[s][u]+1;q.push(v);}}}
    for(int u=0;u<n;++u){int ecc=0,through=0;I64 sum=0;for(int a=0;a<n;++a){ecc=std::max(ecc,d[u][a]);sum+=d[u][a];for(int b=0;b<n;++b)if(d[a][u]+d[u][b]==d[a][b])through=std::max(through,d[a][b]);}std::cout<<ecc<<' '<<sum<<' '<<through<<'\n';}
    I64 best=std::numeric_limits<I64>::lowest(),ind=0;
    for(int bits=1;bits<(1<<n);++bits){I64 total=0;int edges=0,count=0;for(int u=0;u<n;++u)if(bits>>u&1){++count;total+=w[u];if(u&&((bits>>p[u])&1))++edges;}
        if(!edges)ind=std::max(ind,total);
        if(count==k&&edges==count-1)best=std::max(best,total);}
    std::vector<int>a(n,-1);I64 ways=0;
    std::function<void(int)>rec=[&](int u){if(u==n){++ways;return;}for(int j=0;j<c;++j)if((mask[u]>>j&1)&&(u==0||a[p[u]]!=j)){a[u]=j;rec(u+1);}};
    rec(0);std::cout<<best<<' '<<ways%1000000007<<' '<<ind<<'\n';
}