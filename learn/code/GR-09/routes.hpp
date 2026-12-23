#pragma once
#include <vector>
#include <algorithm>
#include <optional>
#include <cstdint>
#include <bit>
#include <functional>
#include <limits>
#include <tuple>
#include <string>
#include <cstdlib>
using I64=long long;
using Edge=std::pair<int,int>;
// [region existence]
std::optional<int> euler_start(int n,const std::vector<Edge>&e,bool directed){
    if(e.empty())return 0;
    std::vector<int>in(n),out(n);std::vector<std::vector<int>>weak(n);
    for(auto [u,v]:e){
        ++out[u];++in[v];weak[u].push_back(v);weak[v].push_back(u);
    }
    int start=e[0].first,plus=0,minus=0,odd=0;
    for(int u=0;u<n;++u){
        if(directed){
            int d=out[u]-in[u];
            if(d==1){++plus;start=u;}
            else if(d==-1)++minus;
            else if(d!=0)return std::nullopt;
        }else if((out[u]+in[u])%2){++odd;start=u;}
    }
    if(directed){if(!((plus==0&&minus==0)||(plus==1&&minus==1)))return std::nullopt;}
    else if(odd!=0&&odd!=2)return std::nullopt;
    std::vector<bool>seen(n);std::vector<int>stack{start};seen[start]=true;
    for(std::size_t i=0;i<stack.size();++i)
        for(int v:weak[stack[i]])if(!seen[v]){seen[v]=true;stack.push_back(v);}
    for(int u=0;u<n;++u)if(out[u]+in[u]>0&&!seen[u])return std::nullopt;
    return start;
}
// [endregion]
// [region hierholzer]
struct Trail{std::vector<int>vertex,edge;};
std::optional<Trail> euler_trail(int n,const std::vector<Edge>&e,bool directed){
    auto start=euler_start(n,e,directed);if(!start)return std::nullopt;
    std::vector<std::vector<std::pair<int,int>>>g(n);
    for(int i=0;i<static_cast<int>(e.size());++i){
        auto [u,v]=e[i];g[u].push_back({v,i});
        if(!directed)g[v].push_back({u,i});
    }
    std::vector<std::size_t>next(n);std::vector<bool>used(e.size());
    std::vector<std::pair<int,int>>stack{{*start,-1}};Trail ans;
    while(!stack.empty()){
        auto [u,id]=stack.back();
        while(next[u]<g[u].size()&&used[g[u][next[u]].second])++next[u];
        if(next[u]==g[u].size()){
            ans.vertex.push_back(u);if(id!=-1)ans.edge.push_back(id);stack.pop_back();
        }else{
            auto [v,j]=g[u][next[u]++];used[j]=true;stack.push_back({v,j});
        }
    }
    if(ans.edge.size()!=e.size())return std::nullopt;
    std::reverse(ans.vertex.begin(),ans.vertex.end());std::reverse(ans.edge.begin(),ans.edge.end());
    return ans;
}
// [endregion]
// [region trail_verify]
bool valid_trail(const Trail&t,const std::vector<Edge>&e,bool directed){
    if(t.edge.size()!=e.size()||t.vertex.size()!=e.size()+1)return false;
    std::vector<bool>seen(e.size());
    for(std::size_t i=0;i<t.edge.size();++i){
        int id=t.edge[i];if(id<0||id>=static_cast<int>(e.size())||seen[id])return false;
        seen[id]=true;auto[u,v]=e[id];int a=t.vertex[i],b=t.vertex[i+1];
        if(!(a==u&&b==v)&&!(!directed&&a==v&&b==u))return false;
    }
    return true;
}
// [endregion]
// [region debruijn]
std::string debruijn(int k,int n){
    int vertices=1;for(int i=1;i<n;++i)vertices*=k;
    std::vector<Edge>e;e.reserve(vertices*k);
    for(int u=0;u<vertices;++u)for(int b=0;b<k;++b)e.push_back({u,(u*k+b)%vertices});
    auto t=*euler_trail(vertices,e,true);
    std::string ans(n-1,'0');
    for(int id:t.edge)ans.push_back(static_cast<char>('0'+id%k));
    return ans;
}
// [endregion]
// [region hamilton]
std::optional<std::vector<int>> hamilton(int n,const std::vector<Edge>&e,bool directed=false){
    std::vector<std::uint32_t>out(n),in(n);
    for(auto [u,v]:e){out[u]|=1U<<v;in[v]|=1U<<u;if(!directed){out[v]|=1U<<u;in[u]|=1U<<v;}}
    std::uint32_t all=(1U<<n)-1;std::vector<std::uint32_t>dp(all+1);
    for(int u=0;u<n;++u)dp[1U<<u]=1U<<u;
    for(std::uint32_t mask=1;mask<=all;++mask){
        auto ends=dp[mask];
        while(ends){
            int u=std::countr_zero(ends);ends&=ends-1;
            auto available=out[u]&~mask;
            while(available){
                int v=std::countr_zero(available);available&=available-1;
                dp[mask|(1U<<v)]|=1U<<v;
            }
        }
    }
    if(dp[all]==0)return std::nullopt;
    std::vector<int>path;int u=std::countr_zero(dp[all]);auto mask=all;
    while(mask){
        path.push_back(u);mask^=1U<<u;if(!mask)break;
        u=std::countr_zero(dp[mask]&in[u]);
    }
    std::reverse(path.begin(),path.end());return path;
}
// [endregion]
// [region knight]
std::optional<std::vector<int>> knight_tour(int rows,int cols,int start){
    int n=rows*cols;std::vector<std::vector<int>>g(n);
    constexpr int dr[]={-2,-2,-1,-1,1,1,2,2},dc[]={-1,1,-2,2,-2,2,-1,1};
    for(int u=0;u<n;++u)for(int j=0;j<8;++j){
        int r=u/cols+dr[j],c=u%cols+dc[j];
        if(r>=0&&r<rows&&c>=0&&c<cols)g[u].push_back(r*cols+c);
    }
    if(n%2&&(start/cols+start%cols)%2)return std::nullopt;
    std::vector<bool>used(n);std::vector<int>path{start};used[start]=true;
    auto degree=[&](int u){int count=0;for(int v:g[u])if(!used[v])++count;return count;};
    std::function<bool(int)>dfs=[&](int u){
        if(static_cast<int>(path.size())==n)return true;
        std::vector<std::pair<int,int>>options;
        for(int v:g[u])if(!used[v])options.push_back({degree(v),v});
        std::sort(options.begin(),options.end());
        for(auto [d,v]:options){
            (void)d;used[v]=true;path.push_back(v);
            if(dfs(v))return true;
            path.pop_back();used[v]=false;
        }
        return false;
    };
    if(!dfs(start))return std::nullopt;
    return path;
}
// [endregion]
// [region postman]
constexpr I64 INF=std::numeric_limits<I64>::max()/4;
std::optional<I64> postman(int n,const std::vector<std::tuple<int,int,I64>>&e){
    std::vector<std::vector<I64>>dist(n,std::vector<I64>(n,INF));std::vector<int>degree(n);
    for(int i=0;i<n;++i)dist[i][i]=0;
    I64 base=0;
    for(auto [u,v,w]:e){
        ++degree[u];++degree[v];base+=w;
        dist[u][v]=dist[v][u]=std::min(dist[u][v],w);
    }
    for(int k=0;k<n;++k)for(int i=0;i<n;++i)if(dist[i][k]!=INF)
        for(int j=0;j<n;++j)if(dist[k][j]!=INF)
            dist[i][j]=std::min(dist[i][j],dist[i][k]+dist[k][j]);
    int start=-1;std::vector<int>odd;
    for(int u=0;u<n;++u)if(degree[u]){
        if(start==-1)start=u;
        else if(dist[start][u]==INF)return std::nullopt;
        if(degree[u]%2)odd.push_back(u);
    }
    int k=static_cast<int>(odd.size());
    if(k>20)return std::nullopt;
    std::vector<I64>dp(1U<<k,INF);dp[0]=0;
    for(std::uint32_t mask=1;mask<dp.size();++mask){
        if(std::popcount(mask)%2)continue;
        int u=std::countr_zero(mask);auto rest=mask^(1U<<u);
        for(auto bits=rest;bits;bits&=bits-1){
            int v=std::countr_zero(bits);
            dp[mask]=std::min(dp[mask],dist[odd[u]][odd[v]]+dp[rest^(1U<<v)]);
        }
    }
    return base+dp.back();
}
// [endregion]
