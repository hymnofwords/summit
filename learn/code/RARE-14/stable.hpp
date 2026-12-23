#pragma once
#include <vector>
#include <queue>
#include <algorithm>
using Preferences=std::vector<std::vector<int>>;
// [region ranks]
Preferences ranks(const Preferences&pref){
    int n=(int)pref.size();Preferences rank(n,std::vector<int>(n));
    for(int u=0;u<n;++u)for(int j=0;j<n;++j)rank[u][pref[u][j]]=j;
    return rank;
}
// [endregion]
// [region deferred]
std::vector<int> deferred(const Preferences&a,const Preferences&b){
    int n=(int)a.size();auto rank=ranks(b);
    std::vector<int>mate(n,-1),held(n,-1),next(n);
    std::queue<int>free;
    for(int u=0;u<n;++u)free.push(u);
    while(!free.empty()){
        int u=free.front();free.pop();
        int v=a[u][next[u]++],old=held[v];
        if(old==-1||rank[v][u]<rank[v][old]){
            held[v]=u;mate[u]=v;
            if(old!=-1){mate[old]=-1;free.push(old);}
        }else free.push(u);
    }
    return mate;
}
// [endregion]
// [region verify]
bool stable(const Preferences&a,const Preferences&b,const std::vector<int>&mate){
    int n=(int)a.size();if((int)mate.size()!=n)return false;
    auto ra=ranks(a),rb=ranks(b);std::vector<int>inv(n,-1);
    for(int u=0;u<n;++u){
        int v=mate[u];if(v<0||v>=n||inv[v]!=-1)return false;inv[v]=u;
    }
    for(int u=0;u<n;++u)for(int v=0;v<n;++v)
        if(ra[u][v]<ra[u][mate[u]]&&rb[v][u]<rb[v][inv[v]])return false;
    return true;
}
// [endregion]
// [region extremes]
std::vector<int> inverse(const std::vector<int>&mate){
    std::vector<int>out(mate.size());
    for(int u=0;u<(int)mate.size();++u)out[mate[u]]=u;
    return out;
}
bool unique_stable(const Preferences&a,const Preferences&b){
    return deferred(a,b)==inverse(deferred(b,a));
}
// [endregion]
