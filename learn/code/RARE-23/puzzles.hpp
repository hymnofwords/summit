#pragma once
#include <vector>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <utility>
#include <cstdint>
#include <limits>
using U64=std::uint64_t;
// [region hanoi_count]
U64 hanoi_count(int n){
    if(n==64)return std::numeric_limits<U64>::max();
    return (U64{1}<<n)-1;
}
// [endregion]
// [region hanoi_moves]
template<class Emit>
void hanoi(int n,int from,int to,int spare,Emit emit){
    if(n==0)return;
    hanoi(n-1,from,spare,to,emit);
    emit(from,to);
    hanoi(n-1,spare,to,from,emit);
}
// [endregion]
// [region pancake_greedy]
std::vector<int> pancake_sort(std::vector<int>&a){
    std::vector<int>flips;auto flip=[&](int k){
        std::reverse(a.begin(),a.begin()+k);flips.push_back(k);
    };
    for(int end=(int)a.size();end>1;--end){
        int p=(int)(std::max_element(a.begin(),a.begin()+end)-a.begin());
        if(p==end-1)continue;
        if(p>0)flip(p+1);
        flip(end);
    }
    return flips;
}
// [endregion]
// [region pancake_exact]
int min_flips(const std::vector<int>&a){
    int n=(int)a.size();auto sorted=a;std::sort(sorted.begin(),sorted.end());
    std::string start,target;
    for(int u:a)start.push_back(char('a'+(std::lower_bound(sorted.begin(),sorted.end(),u)-sorted.begin())));
    target=start;std::sort(target.begin(),target.end());
    if(start==target)return 0;
    using Dist=std::unordered_map<std::string,int>;
    Dist da{{start,0}},db{{target,0}};
    std::vector<std::string>fa{start},fb{target};
    auto expand=[&](auto &front,Dist &own,const Dist &other){
        std::vector<std::string>next;int best=std::numeric_limits<int>::max();
        for(auto u:front){
            int d=own.at(u)+1;
            for(int k=2;k<=n;++k){
                std::reverse(u.begin(),u.begin()+k);
                if(own.emplace(u,d).second){
                    next.push_back(u);
                    auto it=other.find(u);if(it!=other.end())best=std::min(best,d+it->second);
                }
                std::reverse(u.begin(),u.begin()+k);
            }
        }
        front=std::move(next);return best;
    };
    while(!fa.empty()&&!fb.empty()){
        int best=fa.size()<=fb.size()?expand(fa,da,db):expand(fb,db,da);
        if(best!=std::numeric_limits<int>::max())return best;
    }
    return -1;
}
// [endregion]
// [region egg_capacity]
U64 floors(U64 drops,int eggs,U64 cap){
    __uint128_t term=1,sum=0;
    for(int i=1;i<=eggs&&U64(i)<=drops;++i){
        term=term*(drops-U64(i)+1)/U64(i);
        sum+=term;
        if(sum>=cap)return cap;
    }
    return static_cast<U64>(sum);
}
U64 egg_drops(U64 n,int eggs){
    if(n==0)return 0;
    U64 lo=0,hi=n;
    while(lo<hi){
        U64 mid=lo+(hi-lo)/2;
        if(floors(mid,eggs,n)>=n)hi=mid;else lo=mid+1;
    }
    return lo;
}
// [endregion]
// [region egg_dp]
int egg_slow(int n,int eggs){
    if(n==0)return 0;
    std::vector<std::vector<int>>dp(eggs+1,std::vector<int>(n+1));
    for(int f=1;f<=n;++f)dp[1][f]=f;
    for(int k=2;k<=eggs;++k)for(int f=1;f<=n;++f){
        dp[k][f]=f;
        for(int x=1;x<=f;++x)dp[k][f]=std::min(dp[k][f],1+std::max(dp[k-1][x-1],dp[k][f-x]));
    }
    return dp[eggs][n];
}
// [endregion]
