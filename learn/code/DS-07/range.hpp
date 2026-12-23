#pragma once
#include <algorithm>
#include <bit>
#include <vector>
#include <limits>
using I64=long long;
// [region prefix]
std::vector<I64> prefix_sums(const std::vector<I64>& a){
    std::vector<I64> p(a.size()+1);
    for(std::size_t i=0;i<a.size();++i)p[i+1]=p[i]+a[i];
    return p;
}
I64 static_sum(const std::vector<I64>& p,int l,int r){return p[r]-p[l];}
// [endregion]
// [region sparse]
struct SparseMin {
    std::vector<std::vector<I64>> table;
    explicit SparseMin(const std::vector<I64>& a){
        int n=static_cast<int>(a.size());
        if(n==0)return;
        table.push_back(a);
        for(int k=1;(1LL<<k)<=n;++k){
            int len=1<<k,half=len/2;
            table.emplace_back(n-len+1);
            for(int i=0;i+len<=n;++i)table[k][i]=std::min(table[k-1][i],table[k-1][i+half]);
        }
    }
    I64 query(int l,int r) const {
        int k=std::bit_width(static_cast<unsigned>(r-l))-1;
        int len=1<<k;
        return std::min(table[k][l],table[k][r-len]);
    }
};
// [endregion]
// [region fenwick]
struct Fenwick {
    std::vector<I64> bit;
    explicit Fenwick(int n):bit(n+1,0){}
    void add(int index,I64 delta){
        for(int i=index+1;i<static_cast<int>(bit.size());i+=i&-i)bit[i]+=delta;
    }
    I64 prefix(int r) const{
        I64 s=0;
        for(int i=r;i>0;i-=i&-i)s+=bit[i];
        return s;
    }
    I64 range(int l,int r) const{return prefix(r)-prefix(l);}
    void build(const std::vector<I64>& a){
        std::fill(bit.begin(),bit.end(),0);
        int n=static_cast<int>(a.size());
        for(int i=1;i<=n;++i){
            bit[i]+=a[i-1];
            int j=i+(i&-i);
            if(j<=n)bit[j]+=bit[i];
        }
    }
    int kth(I64 k) const {
        int n=static_cast<int>(bit.size())-1;
        if(k<=0||k>prefix(n))return -1;
        int pos=0;
        I64 sum=0;
        for(unsigned step=std::bit_floor(static_cast<unsigned>(n));step;step>>=1){
            int next=pos+static_cast<int>(step);
            if(next<=n && sum+bit[next]<k){
                pos=next;
                sum+=bit[next];
            }
        }
        return pos;
    }
};
// [endregion]
// [region inversions]
I64 inversions(const std::vector<I64>& a){
    auto values=a;
    std::sort(values.begin(),values.end());
    values.erase(std::unique(values.begin(),values.end()),values.end());
    Fenwick seen(static_cast<int>(values.size()));
    I64 answer=0,processed=0;
    for(I64 x:a){
        int rank=static_cast<int>(std::lower_bound(values.begin(),values.end(),x)-values.begin());
        answer+=processed-seen.prefix(rank+1);
        seen.add(rank,1);
        ++processed;
    }
    return answer;
}
// [endregion]
