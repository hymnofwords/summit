#pragma once
#include <vector>
#include <algorithm>
#include <limits>
using I64=long long;
constexpr I64 MOD=1000000007;
constexpr I64 NEG=std::numeric_limits<I64>::lowest()/4;
// [region rooted]
struct Rooted {
    std::vector<int> parent,order;
    explicit Rooted(const std::vector<std::vector<int>>& g,int root=0)
        :parent(g.size(),-1),order{root}{
        for(std::size_t i=0;i<order.size();++i){
            int u=order[i];
            for(int v:g[u])if(v!=parent[u]){
                parent[v]=u;
                order.push_back(v);
            }
        }
    }
};
// [endregion]
// [region directions]
struct Directions {
    std::vector<int> down,up,first,second,who;
    Directions(const std::vector<std::vector<int>>&g,const Rooted&t)
        :down(g.size()),up(g.size()),first(g.size()),second(g.size()),who(g.size(),-1){
        for(int i=static_cast<int>(t.order.size())-1;i>=0;--i){
            int u=t.order[i];
            for(int v:g[u])if(t.parent[v]==u){
                int d=down[v]+1;
                if(d>first[u]){
                    second[u]=first[u];
                    first[u]=d;
                    who[u]=v;
                }else if(d>second[u])second[u]=d;
            }
            down[u]=first[u];
        }
        for(int u:t.order)for(int v:g[u])if(t.parent[v]==u){
            int sibling=who[u]==v?second[u]:first[u];
            up[v]=1+std::max(up[u],sibling);
        }
    }
    int eccentricity(int u)const{return std::max(down[u],up[u]);}
};
// [endregion]
// [region distances]
std::vector<I64> distance_sums(const std::vector<std::vector<int>>&g,const Rooted&t){
    int n=static_cast<int>(g.size());
    std::vector<int> size(n,1);
    std::vector<I64> ans(n);
    for(int i=n-1;i>=0;--i){
        int u=t.order[i],p=t.parent[u];
        if(p!=-1){size[p]+=size[u];ans[p]+=ans[u]+size[u];}
    }
    for(int u:t.order)if(t.parent[u]!=-1)
        ans[u]=ans[t.parent[u]]+static_cast<I64>(n)-2LL*size[u];
    return ans;
}
// [endregion]
// [region knapsack]
I64 connected_k(const std::vector<std::vector<int>>&g,const Rooted&t,
                const std::vector<I64>&w,int k){
    std::vector<std::vector<I64>>dp(g.size());
    I64 result=NEG;
    for(int i=static_cast<int>(t.order.size())-1;i>=0;--i){
        int u=t.order[i];dp[u]={NEG,w[u]};
        for(int v:g[u])if(t.parent[v]==u){
            int a=static_cast<int>(dp[u].size())-1;
            int b=static_cast<int>(dp[v].size())-1;
            std::vector<I64>next(std::min(k,a+b)+1,NEG);
            for(int x=1;x<=a;++x)if(dp[u][x]!=NEG){
                next[x]=std::max(next[x],dp[u][x]);
                for(int y=1;y<=b&&x+y<=k;++y)if(dp[v][y]!=NEG)
                    next[x+y]=std::max(next[x+y],dp[u][x]+dp[v][y]);
            }
            dp[u].swap(next);
            std::vector<I64>().swap(dp[v]);
        }
        if(static_cast<int>(dp[u].size())>k)result=std::max(result,dp[u][k]);
    }
    return result;
}
// [endregion]
// [region colouring]
I64 count_colours(const std::vector<std::vector<int>>&g,const Rooted&t,
                  const std::vector<int>&mask,int c){
    std::vector<std::vector<I64>>dp(g.size(),std::vector<I64>(c));
    for(int i=static_cast<int>(t.order.size())-1;i>=0;--i){
        int u=t.order[i];
        for(int j=0;j<c;++j)dp[u][j]=(mask[u]>>j)&1;
        for(int v:g[u])if(t.parent[v]==u){
            I64 total=0;for(I64 x:dp[v])total=(total+x)%MOD;
            for(int j=0;j<c;++j)
                dp[u][j]=dp[u][j]*((total-dp[v][j]+MOD)%MOD)%MOD;
        }
    }
    I64 ans=0;for(I64 x:dp[t.order[0]])ans=(ans+x)%MOD;
    return ans;
}
// [endregion]
// [region independent]
I64 independent(const std::vector<std::vector<int>>&g,const Rooted&t,const std::vector<I64>&w){
    std::vector<I64>out(g.size()),in=w;
    for(int i=static_cast<int>(t.order.size())-1;i>=0;--i){
        int u=t.order[i];
        for(int v:g[u])if(t.parent[v]==u){
            in[u]+=out[v];
            out[u]+=std::max(in[v],out[v]);
        }
    }
    int r=t.order[0];
    return std::max(in[r],out[r]);
}
// [endregion]
// [region through]
int best_through(const Directions&d,int u){
    return d.first[u]+std::max(d.second[u],d.up[u]);
}
// [endregion]
