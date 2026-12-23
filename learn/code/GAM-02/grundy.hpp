#pragma once
#include <vector>
#include <optional>
#include <algorithm>
#include <cstdint>
using U64=std::uint64_t;
// [region mex]
int mex(const std::vector<int>&values){
    std::vector<bool>seen(values.size()+1);
    for(int x:values)if(x>=0&&x<static_cast<int>(seen.size()))seen[x]=true;
    for(int x=0;x<static_cast<int>(seen.size());++x)if(!seen[x])return x;
    return static_cast<int>(seen.size());
}
// [endregion]
// [region dag]
std::optional<std::vector<int>> grundy_dag(const std::vector<std::vector<int>>&g){
    int n=static_cast<int>(g.size());std::vector<int>indeg(n),order,sg(n);
    for(const auto&v:g)for(int u:v)++indeg[u];
    for(int u=0;u<n;++u)if(indeg[u]==0)order.push_back(u);
    for(std::size_t i=0;i<order.size();++i)for(int v:g[order[i]])if(--indeg[v]==0)order.push_back(v);
    if(static_cast<int>(order.size())!=n)return std::nullopt;
    for(int i=n-1;i>=0;--i){
        int u=order[i];std::vector<int>options;
        for(int v:g[u])options.push_back(sg[v]);
        sg[u]=mex(options);
    }
    return sg;
}
// [endregion]
// [region sums]
int nimber_sum(const std::vector<int>&sg,const std::vector<int>&states){
    int total=0;for(int u:states)total^=sg[u];return total;
}
std::pair<int,int> winning_option(const std::vector<std::vector<int>>&g,
                                    const std::vector<int>&sg,const std::vector<int>&states){
    int total=nimber_sum(sg,states);
    if(total==0)return {-1,-1};
    for(int i=0;i<static_cast<int>(states.size());++i){
        int u=states[i],target=sg[u]^total;
        if(target>=sg[u])continue;
        for(int v:g[u])if(sg[v]==target)return {i,v};
    }
    return {-1,-1};
}
// [endregion]
// [region staircase]
U64 stair_value(const std::vector<U64>&a){
    U64 value=0;for(std::size_t i=0;i<a.size();i+=2)value^=a[i];return value;
}
std::pair<int,U64> stair_move(const std::vector<U64>&a){
    U64 x=stair_value(a);
    if(!x)return {-1,0};
    for(int i=0;i<static_cast<int>(a.size());i+=2){
        U64 target=a[i]^x;
        if(target<a[i])return {i,a[i]-target};
    }
    return {-1,0};
}
// [endregion]
// [region subtraction]
std::vector<int> subtraction_grundy(int n,const std::vector<int>&moves){
    std::vector<int>g(n+1);
    for(int s=1;s<=n;++s){
        std::vector<int>opts;
        for(int d:moves)if(d<=s)opts.push_back(g[s-d]);
        g[s]=mex(opts);
    }
    return g;
}
// [endregion]
// [region split]
std::vector<int> split_grundy(int n){
    std::vector<int>g(n+1);
    for(int s=3;s<=n;++s){
        std::vector<int>opts;
        for(int a=1;a<s-a;++a)opts.push_back(g[a]^g[s-a]);
        g[s]=mex(opts);
    }
    return g;
}
// [endregion]
// [region half]
int half_grundy(U64 n){
    int answer=0;while(n){++answer;n>>=1;}return answer;
}
// [endregion]
// [region misere]
bool misere_win(const std::vector<U64>&a){
    U64 x=0;int big=0,ones=0;
    for(U64 v:a){x^=v;big+=v>1;ones+=v==1;}
    return big?x!=0:ones%2==0;
}
std::pair<int,U64> misere_move(const std::vector<U64>&a){
    if(!misere_win(a))return {-1,0};
    int big=0,ones=0,index=-1;U64 x=0;
    for(int i=0;i<static_cast<int>(a.size());++i){
        x^=a[i];ones+=a[i]==1;
        if(a[i]>1){++big;index=i;}
    }
    if(big==0){
        for(int i=0;i<static_cast<int>(a.size());++i)if(a[i]==1)return {i,1};
        return {-1,0};
    }
    if(big==1){
        U64 target=ones%2==0?1:0;
        return {index,a[index]-target};
    }
    for(int i=0;i<static_cast<int>(a.size());++i){
        U64 target=a[i]^x;if(target<a[i])return {i,a[i]-target};
    }
    return {-1,0};
}
// [endregion]
