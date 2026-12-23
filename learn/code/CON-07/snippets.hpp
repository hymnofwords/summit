#pragma once
#include <algorithm>
#include <functional>
#include <limits>
#include <numeric>
#include <queue>
#include <vector>
using I64=long long;
// [region dsu]
struct DSU {
    std::vector<int> parent,size;
    explicit DSU(int n):parent(n),size(n,1){std::iota(parent.begin(),parent.end(),0);}
    int find(int v){while(v!=parent[v]){parent[v]=parent[parent[v]];v=parent[v];}return v;}
    bool join(int a,int b){a=find(a);b=find(b);if(a==b)return false;if(size[a]<size[b])std::swap(a,b);parent[b]=a;size[a]+=size[b];return true;}
};
// [endregion]
// [region bit]
struct Fenwick {
    std::vector<I64> bit;
    explicit Fenwick(int n):bit(n+1){}
    void add(int index,I64 delta){for(int i=index+1;i<static_cast<int>(bit.size());i+=i&-i)bit[i]+=delta;}
    I64 prefix(int r) const {I64 s=0;for(int i=r;i>0;i-=i&-i)s+=bit[i];return s;}
    I64 range(int l,int r) const {return prefix(r)-prefix(l);}
};
// [endregion]
// [region segment]
struct SegmentSum {
    int size;
    std::vector<I64> tree;
    explicit SegmentSum(int n):size(1){while(size<n)size*=2;tree.assign(2*size,0);}
    void set(int p,I64 x){int i=p+size;tree[i]=x;while(i>1){i/=2;tree[i]=tree[2*i]+tree[2*i+1];}}
    I64 range(int l,int r) const {I64 ans=0;for(l+=size,r+=size;l<r;l/=2,r/=2){if(l&1)ans+=tree[l++];if(r&1)ans+=tree[--r];}return ans;}
};
// [endregion]
// [region modpow]
constexpr I64 MOD=1000000007;
I64 power(I64 a,I64 exponent) {
    a%=MOD;if(a<0)a+=MOD;
    I64 result=1;
    while(exponent>0){if(exponent&1)result=result*a%MOD;a=a*a%MOD;exponent/=2;}
    return result;
}
// [endregion]
// [region ncr]
struct Choose {
    std::vector<I64> f,inv;
    explicit Choose(int n):f(n+1,1),inv(n+1,1) {
        for(int i=1;i<=n;++i)f[i]=f[i-1]*i%MOD;
        inv[n]=power(f[n],MOD-2);
        for(int i=n;i>0;--i)inv[i-1]=inv[i]*i%MOD;
    }
    I64 get(int n,int k) const {
        if(k<0||k>n)return 0;
        return f[n]*inv[k]%MOD*inv[n-k]%MOD;
    }
};
// [endregion]
// [region shortest]
constexpr I64 INF=std::numeric_limits<I64>::max()/4;
using Edge=std::pair<int,I64>;
std::vector<I64> distances(const std::vector<std::vector<Edge>>& graph,int start) {
    std::vector<I64> d(graph.size(),INF);
    using Item=std::pair<I64,int>;
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
    d[start]=0;q.push({0,start});
    while(!q.empty()){
        auto [cost,u]=q.top();q.pop();
        if(cost!=d[u])continue;
        for(auto [v,w]:graph[u]){
            if(w>=INF-cost)continue;
            I64 next=cost+w;
            if(next<d[v]){d[v]=next;q.push({next,v});}
        }
    }
    return d;
}
// [endregion]
