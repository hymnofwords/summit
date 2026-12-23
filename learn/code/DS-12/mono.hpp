#pragma once
#include <algorithm>
#include <deque>
#include <limits>
#include <stdexcept>
#include <vector>
using I64=long long;
// [region neighbours]
std::vector<int> previous_smaller(const std::vector<I64>& a){
    std::vector<int> stack,ans(a.size(),-1);
    for(int i=0;i<static_cast<int>(a.size());++i){
        while(!stack.empty()&&a[stack.back()]>=a[i])stack.pop_back();
        if(!stack.empty())ans[i]=stack.back();
        stack.push_back(i);
    }
    return ans;
}
std::vector<int> next_greater(const std::vector<I64>& a){
    std::vector<int> stack,ans(a.size(),-1);
    for(int i=static_cast<int>(a.size())-1;i>=0;--i){
        while(!stack.empty()&&a[stack.back()]<=a[i])stack.pop_back();
        if(!stack.empty())ans[i]=stack.back();
        stack.push_back(i);
    }
    return ans;
}
// [endregion]
// [region histogram]
I64 histogram(const std::vector<I64>& h){
    int n=static_cast<int>(h.size());std::vector<int> stack;I64 best=0;
    for(int i=0;i<=n;++i){
        while(!stack.empty()&&(i==n||h[stack.back()]>=h[i])){
            int j=stack.back();stack.pop_back();
            int left=stack.empty()?-1:stack.back();
            best=std::max(best,h[j]*(i-left-1));
        }
        if(i<n)stack.push_back(i);
    }
    return best;
}
I64 grid_rectangle(const std::vector<std::vector<int>>& grid){
    if(grid.empty())return 0;
    std::vector<I64> heights(grid[0].size(),0);I64 best=0;
    for(const auto& row:grid){
        for(std::size_t j=0;j<row.size();++j)heights[j]=row[j]?heights[j]+1:0;
        best=std::max(best,histogram(heights));
    }
    return best;
}
// [endregion]
// [region window]
std::vector<I64> window_min(const std::vector<I64>& a,int k){
    std::deque<int> q;std::vector<I64> result;
    for(int i=0;i<static_cast<int>(a.size());++i){
        while(!q.empty()&&q.front()<=i-k)q.pop_front();
        while(!q.empty()&&a[q.back()]>=a[i])q.pop_back();
        q.push_back(i);
        if(i+1>=k)result.push_back(a[q.front()]);
    }
    return result;
}
// [endregion]
// [region minqueue]
struct MinStack {
    std::vector<std::pair<I64,I64>> data;
    bool empty()const{return data.empty();}
    void push(I64 x){data.push_back({x,empty()?x:std::min(x,data.back().second)});}
    I64 pop(){I64 x=data.back().first;data.pop_back();return x;}
    I64 min()const{return data.back().second;}
};
struct MinQueue {
    MinStack in,out;
    void push(I64 x){in.push(x);}
    void refill(){if(out.empty())while(!in.empty())out.push(in.pop());}
    bool empty()const{return in.empty()&&out.empty();}
    I64 pop(){if(empty())throw std::logic_error("empty queue");refill();return out.pop();}
    I64 min()const{if(empty())throw std::logic_error("empty queue");if(in.empty())return out.min();if(out.empty())return in.min();return std::min(in.min(),out.min());}
};
// [endregion]
// [region dp]
I64 max_jump_score(const std::vector<I64>& a,int k){
    std::vector<I64> dp(a.size());std::deque<int> q;
    dp[0]=a[0];q.push_back(0);
    for(int i=1;i<static_cast<int>(a.size());++i){
        while(q.front()<i-k)q.pop_front();
        dp[i]=a[i]+dp[q.front()];
        while(!q.empty()&&dp[q.back()]<=dp[i])q.pop_back();
        q.push_back(i);
    }
    return dp.back();
}
// [endregion]
